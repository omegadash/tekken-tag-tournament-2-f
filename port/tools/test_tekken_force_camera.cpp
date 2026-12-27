#include "../src/runtime/kernel/tekken_force_camera_follow.h"
#include "../src/runtime/kernel/tekken_force_arena.h"
#include "../src/runtime/kernel/tekken_force_stage_hud.h"
#include "../src/runtime/kernel/tekken_force_pause.h"
#include <cassert>
#include <cmath>
#include <cstdio>

static void TestDifficulty()
{
    using namespace tekken_force;
    DifficultyMenu menu;
    assert(!menu.Sample(0x1000) && menu.selected == Difficulty::Normal);
    assert(!menu.Sample(0) && !menu.Sample(4) && menu.selected == Difficulty::Easy);
    assert(!menu.Sample(4) && menu.selected == Difficulty::Easy);
    assert(!menu.Sample(0) && !menu.Sample(1) && menu.selected == Difficulty::VeryHard);
    assert(!menu.Sample(0) && !menu.Sample(2) && menu.selected == Difficulty::Easy);
    assert(!menu.Sample(0) && !menu.Sample(8) && menu.selected == Difficulty::Normal);
    assert(!menu.Sample(0) && !menu.Sample(0x1008) && !menu.Sample(0x1000));
    assert(!menu.Sample(0) && menu.Sample(0x1000) && !menu.Sample(0x1000));
    auto panel = StageHud::Loading({});
    auto choice = panel;
    for (int i = 0; i < 4; ++i)
    {
        choice.difficultyChoice = i;
        assert(!panel.SameArtwork(choice));
        panel = choice;
    }
}

static void TestForcePause()
{
    using namespace tekken_force;
    PauseMenu menu;
    auto press = [&](uint16_t key) {
        assert(menu.Sample(0,Difficulty::Hard) == PauseAction::None);
        return menu.Sample(key,Difficulty::Hard);
    };
    assert(menu.Sample(0x10,Difficulty::Hard) == PauseAction::None);
    assert(press(0x1000) == PauseAction::RetryRun);
    assert(press(2) == PauseAction::None && menu.row == 1);
    assert(menu.Sample(2,Difficulty::Hard) == PauseAction::None && menu.row == 1);
    assert(press(0x1000) == PauseAction::RetryStage);
    press(2);
    assert(press(0x1000) == PauseAction::CharacterSelect);
    press(2);
    assert(press(0x1000) == PauseAction::None && menu.editing);
    assert(menu.picker.selected == Difficulty::Hard);
    assert(menu.Sample(0x1000,Difficulty::Hard) == PauseAction::None);
    press(8);
    assert(menu.picker.selected == Difficulty::VeryHard);
    assert(press(0x2000) == PauseAction::None && !menu.editing);
    press(0x1000);
    assert(menu.picker.selected == Difficulty::Hard);
    press(4);
    assert(press(0x1000) == PauseAction::ChangeDifficulty && menu.picker.selected == Difficulty::Normal);
    menu = {};
    press(1);
    assert(press(0x1000) == PauseAction::Exit);
    press(2);
    assert(menu.row == 0 && press(0x2000) == PauseAction::Resume);
    assert(press(0x10) == PauseAction::Resume);
    auto hud = StageHud::Loading({});
    auto other = hud;
    other.pauseChoice = 0;
    assert(!hud.SameArtwork(other));
    hud = other;
    other.pauseChoice = 4;
    assert(!hud.SameArtwork(other));
}

static void TestClassicCamera()
{
    using namespace tekken_force;
    // Direct Backstreets observations. Each call receives the preceding
    // floor position and mode. A trigger crossed by 19 stays crossed.
    Stage arena;
    arena.scroll = 1515;
    arena.Camera(1655, -2);
    assert(arena.scroll == 1555 && arena.camera.pitch == 10922);
    arena.SetMode(1);
    arena.Camera(2595, -784);
    assert(arena.scroll == 1555 && arena.camera.pitch == 11013 && arena.camera.pitchGoal == 11650);
    arena.Camera(2572, -811);
    assert(arena.camera.pitch == 11104 && arena.camera.pitchGoal == 11741);
    arena.Camera(2565, -824);
    assert(arena.camera.pitch == 11183 && arena.camera.pitchGoal == 11741);
    for (int tick = 0; tick < 90; ++tick) arena.Camera(3265, -696);
    assert(arena.scroll == 1555 && arena.camera.pitch == 11734);
    for (int tick = 0; tick < 30; ++tick) arena.Camera(2999, 1900);
    assert(arena.camera.pitch == 10922);

    // A depth change affects the projected horizontal pixel too.
    arena.SetMode(0);
    arena.scroll = 3140;
    arena.camera = {11456,11650};
    arena.Camera(3264, -815);
    assert(arena.scroll == 3175 && arena.camera.pitch == 11480);

    arena = {};
    arena.chapter = 3;
    arena.Camera(0,0);
    assert(arena.scroll == 220);
    constexpr float wall = -478; // 800B6C0C after 220 units on the bank
    assert(arena.camera.WallCenter(3,int(arena.scroll)) == wall);
    float x = wall - 1000, z = -2400;
    arena.Constrain(x,z);
    assert(z == -2026);
    x = arena.scroll + 5000;
    z = 0;
    arena.Constrain(x,z);
    assert(x == wall + 3090);
    x = arena.scroll - 5000;
    arena.Constrain(x,z,true);
    assert(x == wall - 4200);
    x = arena.scroll + 5000;
    arena.Constrain(x,z,true);
    assert(x == wall + 4200);
    arena.chapter = 4;
    arena.Constrain(x,z);
    assert(x == arena.scroll + 2886);

    // Each world basis must give a unit camera up vector perpendicular
    // to the sight line. Check the banked stage and the flat secret fight.
    constexpr float projectionX = 2.14457f, projectionY = 3.81256f;
    for (int chapter : {0,3,4})
        for (float angle : {0.f, .72f, -1.7f})
        {
            const float rx = std::cos(angle), rz = std::sin(angle);
            const auto pose = arena.camera.View(chapter, {5000.f,20.f,8000.f}, rx, rz, 8256.f, projectionY);
            float dot = 0.f, length = 0.f;
            for (int i=0; i<3; ++i)
            {
                dot += (pose.target[i] - pose.eye[i]) * pose.up[i];
                length += pose.up[i] * pose.up[i];
            }
            assert(std::abs(dot) < .01f && std::abs(length - 1.f) < .0001f);
            const float bank = pose.up[0]*rx + pose.up[2]*rz;
            assert(chapter == 3 ? bank > .18f : std::abs(bank) < .0001f);
        }

    // Project the same upright and knocked-down points as the live trace.
    // With the captured native lens and the default pullback both must
    // remain inside the safe view even at the Fortress foreground corners.
    using Framing = classic::CameraTrack::Framing;
    const auto screen = [&](float x, float z, float height, Framing* framing = nullptr) {
        auto p = arena.camera.View(arena.chapter, {}, 1, 0, 4800.f*1.72f, projectionY);
        if (framing) framing->Apply(p,{x,height,-z},projectionX,projectionY);
        const auto& up = p.up;
        float fx = p.target[0]-p.eye[0], fy = p.target[1]-p.eye[1], fz = p.target[2]-p.eye[2];
        const float length = std::hypot(fx,fy,fz);
        fx /= length;
        fy /= length;
        fz /= length;
        x -= p.eye[0];
        z = -z - p.eye[2];
        const float y = height - p.eye[1];
        const float d = fx*x + fy*y + fz*z;
        const float across = x*(fy*up[2]-fz*up[1]) + y*(fz*up[0]-fx*up[2]) + z*(fx*up[1]-fy*up[0]);
        return std::array<float,2>{.5f+.5f*projectionX*across/d,
                                   .5f-.5f*projectionY*(x*up[0]+y*up[1]+z*up[2])/d};
    };
    arena = {};
    assert(std::abs(screen(0,0,0)[1] - .85712f) < .0001f);
    Framing framing;
    assert(screen(0,0,1100) == screen(0,0,1100,&framing));

    // Two live Backstreets attacks began outside the right edge.
    // Track only the image plane. The same view must keep P1 safe
    // without changing the original tilt, floor scroll or lens.
    using Track = classic::CameraTrack;
    const auto checkPair = [&](int pitch, Track::Point player, Track::Point enemy) {
        arena.camera.pitch = pitch;
        Framing pair;
        const auto original = arena.camera.View(0,{},1,0,8256.f,projectionY);
        const auto horizontal = [&](const Track::Pose& pose, Track::Point point) {
            const auto& up = pose.up;
            const float distance = (point[1]-pose.eye[1])*up[2] - (point[2]-pose.eye[2])*up[1];
            return .5f + .5f*projectionX*(point[0]-pose.eye[0])/distance;
        };
        assert(horizontal(original,enemy) > .975f || horizontal(original,enemy) < .025f);
        for (int t=0;t<15;++t)
        {
            auto pose = original;
            const float previous = pair.across;
            pair.Apply(pose,player,projectionX,projectionY,&enemy);
            assert(std::abs(pair.across-previous) < .0351f);
            assert(horizontal(pose,player) > .025f && horizontal(pose,player) < .975f);
            assert(pose.up == original.up && arena.camera.pitch == pitch);
            if (t == 14) assert(horizontal(pose,enemy) > .025f && horizontal(pose,enemy) < .975f);
        }
    };
    for (float sign : {-1.f,1.f})
    {
        checkPair(16184,{2192*sign,1100,2110},{3301*sign,1100,1804});
        checkPair(15194,{2260*sign,1100,1904},{3403*sign,1100,1911});
    }

    // Smooth the transition to full melee framing on both sides.
    assert(Framing::ApproachWeight(5000)==0 && Framing::ApproachWeight(3300)==0);
    assert(Framing::ApproachWeight(2900)==.5f && Framing::ApproachWeight(2500)==1);
    for (float sign : {-1.f,1.f})
    {
        float previous = 0;
        for (int d=3300; d>=2400; d-=100)
        {
            const float weight = Framing::ApproachWeight(float(d));
            const float pan = Framing::Pair(0,.35f*sign,1.02f*sign,1,-.94f,.94f,0,0,weight);
            assert(pan*sign >= previous && pan*sign <= .035f);
            previous = pan*sign;
            assert(Framing::Pair(0,0,.30f,1,-.94f,.94f,0,0,weight)==0);
        }
        assert(previous > .02f);
    }

    // Backstreets, right edge. The supporting body was 1,520 units
    // from the player and 1,307 closer to the camera. Its projection
    // must still influence the framing when another soldier has the turn.
    arena.camera.pitch = Track::initialPitch;
    for (float sign : {-1.f,1.f})
    {
        const Track::Point player{3011*sign,1100,-947};
        const Track::Point owner{2130*sign,1100,-320};
        const Track::Point wing{3786*sign,1100,360};
        auto pose = arena.camera.View(0,{},1,0,8256.f,projectionY);
        Framing pair, group;
        auto single = pose;
        pair.Apply(single,player,projectionX,projectionY,&owner);
        group.Apply(pose,player,projectionX,projectionY,&owner,&wing);
        assert((group.across-pair.across)*sign > 0 && std::abs(group.across) <= .035f);
        // Do not snap home when a death or departure releases the offset.
        assert(std::abs(Framing::Follow(.4f*sign,0,-.94f,.94f)-.365f*sign)<.0001f);
        assert(Framing::Pair(0,0,1.1f*sign,1,-.94f,.94f,-1.3f*sign,1) ==
               Framing::Pair(0,0,1.1f*sign,1,-.94f,.94f));
    }

    // The pitch takes several ticks to settle after a sudden fall. These
    // are the actual Badlands and Darkness positions relative to scroll.
    arena.chapter = 1;
    arena.camera.pitch = 13099;
    assert(screen(-2711.29f,-2165.28f,450)[1] > .90f);
    assert(screen(-2711.29f,-2165.28f,450,&framing)[1] < .90f);
    arena.camera.pitch = 13190;
    assert(screen(-2732.80f,-2200,450,&framing)[1] < .90f);
    arena.chapter = 2;
    framing = {};
    for (int pitch = 11104; pitch <= 13015; pitch += 91)
    {
        arena.camera.pitch = pitch;
        const auto xy = screen(-813.23f,-2064.19f,450,&framing);
        assert(xy[1] > .13f && xy[1] < .90f && !framing.across);
        assert(arena.camera.pitch == pitch);
    }
    const float low = framing.vertical;
    assert(low < 0.f);
    screen(0,0,1100,&framing);
    assert(framing.vertical > low && framing.vertical < 0.f);
    for (int tick=0; tick<60; ++tick) screen(0,0,1100,&framing);
    assert(!framing.vertical);

    // Before pitch settles, cover the bank, standard and secret stages
    // as well as both sides of the arena. A camera correction cannot
    // change a stage boundary or feed back into the scroll coordinate.
    for (int chapter : {0,3,4})
        for (int edge : {-1,1})
        {
            arena = {};
            arena.chapter = chapter;
            arena.SetMode(1);
            float x = edge*4300.f, z = -2300.f;
            arena.Constrain(x,z);
            framing = {};
            for (float height : {1100.f,450.f,2500.f,450.f})
            {
                const auto xy = screen(x,z,height,&framing);
                assert(xy[0] > .025f && xy[0] < .975f && xy[1] > .13f && xy[1] < .90f);
            }
            assert(!arena.scroll && arena.camera.pitch == classic::CameraTrack::initialPitch);
        }
    for (int chapter : {0,3,4})
        for (int edge : {-1,1})
            for (int depth = -2300; depth <= 2300; depth += 50)
            {
                arena = {};
                arena.chapter = chapter;
                arena.SetMode(1);
                float x = edge*4300.f, z = float(depth);
                arena.Constrain(x,z);
                for (int tick=0; tick<90; ++tick) arena.Camera(x,z);
                for (float height : {450.f,1100.f})
                {
                    const auto xy = screen(x,z,height);
                    assert(xy[0] > .025f && xy[0] < .975f && xy[1] > .13f && xy[1] < .90f);
                }
            }
}

int main()
{
    TestClassicCamera();
    TestForcePause();
    TestDifficulty();
    {
        using tekken_force::AutomaticRunAttack;
        for (auto name : {"Co_runspA00", "Co_runsp_01", "Co_runchop", "Co_runrk00"})
            assert(AutomaticRunAttack(name));
        for (auto name : {"sRUN__02F", "Mt_lp00", "sWALK_00F", ""})
            assert(!AutomaticRunAttack(name));
        tekken_force::WakeProtection wake;
        // Darkness. After the running kick the player is still down
        // when a second soldier runs past at +63, then briefly enters
        // posture 5. Neither contact window reopens until recovery.
        for (unsigned age=1; age<=63; ++age)
        {
            wake.Sample(age == 63 ? 5 : 14, false, 0);
            assert(wake.waiting);
        }
        wake.Sample(1, true, 0);
        assert(!wake.waiting);
        wake.Sample(25, false, 0); // Ordinary jumps do not arm the latch.
        assert(!wake.waiting);
        for (unsigned posture : {12u, 14u, 20u})
        {
            wake.Sample(posture, false, 1);
            assert(wake.waiting);
            for (int tick = 0; tick < 20; ++tick)
            {
                wake.Sample(2, false, 1);
                assert(wake.waiting); // Miguel previously struck during this interval.
            }
            wake.Sample(3, true, 0);
            assert(!wake.waiting);
        }
        wake.Sample(14, false, 0);
        wake.Sample(1, false, 0);
        assert(wake.waiting);
        wake.Sample(1, false, 5);
        assert(wake.waiting);
        wake.Sample(1, false, 2); // Buffered attack without a walking frame.
        assert(!wake.waiting);
        wake.Sample(12, false, 0);
        wake = {};
        assert(!wake.waiting);
    }
    {
        using tekken_force::ExtraDefeat;
        ExtraDefeat ko;
        for (unsigned f = 1; f <= 20; ++f)
            assert(ko.Tick(10, f, false, false) == ExtraDefeat::Continue);
        for (int i = 0; i < 2; ++i) assert(ko.Tick(10, 20, false, false) == ExtraDefeat::Continue);
        assert(ko.Tick(10, 20, false, false) == ExtraDefeat::Fall);
        for (int i = 0; i < 2; ++i) assert(ko.Tick(10, 20, false, true) == ExtraDefeat::Continue);
        assert(ko.Tick(10, 20, false, true) == ExtraDefeat::Remove);
        ko = {};
        assert(ko.Tick(15, 1, false, true) == ExtraDefeat::Fall);
        for (unsigned f = 1; f < 40; ++f)
            assert(ko.Tick(41, f, true, false) == ExtraDefeat::Continue);
        ko = {};
        for (int i = 0; i < 6; ++i) assert(ko.Tick(20, 7, true, false) == ExtraDefeat::Continue);
        assert(ko.Tick(20, 7, true, false) == ExtraDefeat::Remove);
    }
    using tekken_force::StandingMoveFloor;
    assert(StandingMoveFloor(true,false,1,true,false));
    assert(!StandingMoveFloor(false,false,1,true,false)); // GO or free movement
    assert(!StandingMoveFloor(true,true,1,true,false));   // chord or strike
    assert(!StandingMoveFloor(true,false,12,true,false)); // paired throw
    assert(!StandingMoveFloor(true,false,14,true,false)); // downed
    assert(!StandingMoveFloor(true,false,1,true,true));   // walk transition
    assert(StandingMoveFloor(true,false,1,false,true,true)); // native dash
    assert(StandingMoveFloor(true,false,2,false,true,true)); // first dash after KO
    assert(!StandingMoveFloor(true,false,2,false,true,false));
    assert(!StandingMoveFloor(true,false,12,false,true,true));
    assert(!StandingMoveFloor(false,false,1,false,true,true)); // free dash
    assert(!StandingMoveFloor(true,false,1,false,false)); // no prior move

    using tekken_force::LaunchFloor;
    assert(LaunchFloor(14,"sDw_UP_11_"));
    assert(LaunchFloor(14,"sDw_AIR00_"));
    assert(LaunchFloor(14,"aDw_vertical")); // relaunch from the floor
    assert(LaunchFloor(14,"Tco_dwupR50"));
    assert(LaunchFloor(15,"Tco_dwupR50",true));
    assert(LaunchFloor(2,"Co_UokiStL0",true));
    assert(!LaunchFloor(2,"Co_UokiStL0"));
    assert(!LaunchFloor(1,"sDw_UP_11_"));
    assert(!LaunchFloor(14,""));
    assert(!LaunchFloor(12,"dwDWN_01U"));
    assert(!LaunchFloor(14,"cOKI_00"));
    assert(!LaunchFloor(2,"sOKI_00"));
    assert(LaunchFloor(12,"dwDWN_01U",true));
    assert(LaunchFloor(12,"dwKAM_00U",true));
    assert(LaunchFloor(14,"dDw_OUC00_",true));
    assert(!LaunchFloor(14,"dDw_OUC00_"));
    assert(!LaunchFloor(12,"dDw_OUC00_",true));
    assert(LaunchFloor(14,"cOKI_L0",true));
    assert(LaunchFloor(2,"sOKI_R0",true));
    assert(LaunchFloor(6,"Co_UokiCrL0",true));
    assert(!LaunchFloor(12,"Mt_rpk_y",true)); // paired throw
    assert(!LaunchFloor(1,"sWALK_F",true));

    using tekken_force::Phase;
    using tekken_force::Stage;
    using tekken_force::StageHud;
    assert(tekken_force::ForwardRun("sRUN__00F") && tekken_force::ForwardRun("sRUN__03F"));
    assert(!tekken_force::ForwardRun("sRUN__02B") && !tekken_force::ForwardRun("sRUN__02F_atk"));
    assert(StageHud{}.wave == 0);
    tekken_force::LockMarker marker;
    marker.Track(1,1,20,2050,0);
    marker.Track(2,1,24,2040,0);
    assert(marker.x == 20 && marker.y == 2050);
    marker.Track(2,1,450,1100,0);
    assert(marker.x == 20);
    marker.Track(3,1,450,1100,0);
    assert(marker.x == 418 && marker.y == 1185);
    marker.Track(3,2,-500,2050,0);
    assert(marker.x == -500 && marker.y == 2050);
    const auto firstLoad = StageHud::Loading({});
    assert(firstLoad.loading && firstLoad.arena == Stage::firstArena && !firstLoad.wave && !firstLoad.score);
    assert(!firstLoad.SameArtwork(StageHud{}));
    tekken_force::Run loading;
    loading.chapter = 1;
    loading.arena = Stage::arenas[1];
    loading.entryScore = 4600;
    const auto secondLoad = StageHud::Loading(loading);
    assert(secondLoad.loading && secondLoad.arena == Stage::arenas[1] && secondLoad.score == 4600);
    assert(!firstLoad.SameArtwork(secondLoad));
    loading.entryScore = 0;
    assert(!secondLoad.SameArtwork(StageHud::Loading(loading)));
    tekken_force::Stage soldiers;
    soldiers.phase = tekken_force::Phase::Fight;
    soldiers.Spawn(0,1000,50,0,0);
    soldiers.Spawn(3,2000,-40,3,1);
    auto both = StageHud::From(soldiers,0,"");
    assert(both.ranks[0] == 0 && both.ranks[1] == 3);
    soldiers.actors[0].life = 0;
    auto lone = StageHud::From(soldiers,0,"");
    assert(lone.ranks[0] == -1 && lone.ranks[1] == 3 && lone.SameArtwork(both));
    soldiers.Spawn(0,-900,10,2,0);
    assert(StageHud::From(soldiers,0,"").ranks[0] == 2);
    soldiers.SetMode(2);
    assert(StageHud::From(soldiers,0,"").ranks[1] == -1);
    StageHud moved;
    moved.marked = true;
    moved.markerX = .5f;
    moved.feet[1] = {true,.7f,.6f};
    assert(moved.ArrowShift() == 0);
    moved.advanceTick = 20;
    assert(moved.ArrowShift() == 10);
    moved.advanceTick = 40;
    assert(moved.ArrowShift() == 0);
    auto& sky = moved.scenery;
    assert(!sky.left && !sky.right);
    sky.Begin(120,1310);
    sky.Protect(.5f,false);
    assert(sky.left == .19f && sky.right == .19f && sky.seconds == 2 && sky.scroll == 1310);
    sky.Protect(.30f,false);
    assert(sky.left > .11f && sky.left < .13f);
    sky.Protect(.77f,true);
    assert(!sky.right);
    sky.Protect(-.03f,true);
    assert(!sky.left && !sky.right);
    moved.rewardTicks = 45;
    moved.resultTicks = 15;
    assert(moved.SameArtwork(StageHud{}));
    assert(moved.RewardFraction() == 1 && moved.AwardFraction(0) == .5f);
    for (unsigned i=0; i<=135; ++i)
    {
        moved.resultTicks = i;
        unsigned complete = 0;
        for (unsigned column=0; column<3; ++column)
        {
            const float fraction = moved.AwardFraction(column);
            assert(fraction >= 0 && fraction <= 1);
            if (fraction == 1) ++complete;
        }
        assert(complete == StageHud::ResultStep(i));
    }
    soldiers.frames = tekken_force::Stage::maxFrames;
    soldiers.timeFlash = 45;
    soldiers.timeGain = 2;
    const auto capped = StageHud::From(soldiers,0,"");
    assert(capped.clockFull && capped.RewardFraction() == 1);
    soldiers.frames -= 8;
    soldiers.timeFlash -= 8;
    auto delayed = StageHud::From(soldiers,0,"");
    assert(delayed.clockFull && delayed.SameArtwork(capped));
    soldiers.timeFlash = 0;
    delayed = StageHud::From(soldiers,0,"");
    assert(!delayed.clockFull && !delayed.timeGain && !delayed.RewardFraction());
    soldiers.frames = 601;
    assert(!StageHud::From(soldiers,0,"").warningTicks);
    soldiers.frames = 600;
    auto warning = StageHud::From(soldiers,0,"");
    assert(warning.WarningWidth() == 160.f);
    soldiers.frames = 570;
    auto half = StageHud::From(soldiers,0,"");
    assert(half.WarningWidth() == 152.f && half.SameArtwork(warning));
    half.unlocked = true;
    assert(!half.SameArtwork(warning));
    // Badlands on the Classic 30 route. The clock only has ten
    // displayed seconds available at the last bonus step.
    soldiers.phase = tekken_force::Phase::Clear;
    soldiers.chapter = 1;
    soldiers.resultTicks = 119;
    soldiers.frames = 5298;
    soldiers.bossFrames = 429;
    soldiers.Results();
    const auto result = StageHud::From(soldiers,0,"");
    assert(soldiers.bonusTime == 2571 && soldiers.creditedFrames == 642);
    assert(result.seconds == 99 && result.timeBonus == 10 && !result.warningTicks);
    {
        bool armed = false;
        using tekken_force::FreshContinue;
        assert(!FreshContinue(armed,0x1000) && !FreshContinue(armed,0x1000));
        assert(!FreshContinue(armed,0) && !FreshContinue(armed,0x1020));
        assert(!FreshContinue(armed,0) && FreshContinue(armed,0x1000));
        assert(!FreshContinue(armed,0x1000));
    }
    // The Classic script interpreter has its own campaign suite.
    using tekken_force::HorizontalCameraFollow;
    for (float x : {-500.f,-2.f,0.f,2.f,500.f})
        assert(tekken_force::StepAxis(x,600,1,0).z > 0);
    std::array<tekken_force::SupportSpot,4> occupied{};
    for (float edge : {-tekken_force::kArenaHalfDepth,tekken_force::kArenaHalfDepth})
    {
        occupied = {};
        const auto first = tekken_force::ChooseSupport({1700,0},edge,-1,occupied);
        assert(first.offset.x > 0 && std::abs(first.offset.z+edge) <= tekken_force::kArenaHalfDepth);
        occupied[0] = first;
        const auto second = tekken_force::ChooseSupport({1700,0},edge,-1,occupied);
        assert(std::abs(second.offset.x-first.offset.x) >= 800);
        assert(tekken_force::ChooseSupport({1701,1},edge,second.index,occupied).index==second.index);
    }
    for (float edge : {-900.f, 0.f, 900.f})
        for (unsigned i = 0; i < 4; ++i)
        {
            const auto slot = tekken_force::WaitingOffset(i, edge);
            assert(std::abs(edge + slot.z) <= tekken_force::kArenaHalfDepth);
            for (unsigned j = 0; j < i; ++j)
                assert(std::abs(slot.x - tekken_force::WaitingOffset(j, edge).x) >= 1100.f);
        }
    for (float along : {-600.f, 0.f, 600.f})
        for (float depth : {-500.f, 500.f})
        {
            auto slide = tekken_force::ApproachOffset(along, depth, 645, true);
            assert(slide.x * along + slide.z * depth == 0);
            assert(slide.z * depth >= 0 && slide.x != 0);
            auto walk = tekken_force::ApproachOffset(along, depth, 645, false);
            assert(walk.z == depth && std::abs(along - walk.x) == 645);
        }
    for (float sign : {-1.f, 1.f})
    {
        assert(tekken_force::StrikeAligned(sign * 180.f));
        assert(!tekken_force::StrikeAligned(sign * 182.5f));
        assert(!tekken_force::StrikeAligned(sign * 289.8f));
    }
    HorizontalCameraFollow camera;
    // Matched 4.5 m probe. Transition to Fight while decelerating.
    for (float stride : {24.f,54.f})
    {
        camera.Reset(0);
        float x = 0;
        unsigned tick = 0;
        while (x < 4500.f)
        {
            camera.ObserveWalk(x,x+stride);
            x += stride;
            camera.Update(++tick,0,{stride == 54, stride, 4500.f-x});
            assert(!camera.chasing && camera.velocity <= camera.kAdvanceStep);
        }
        const float stop = camera.center;
        for (unsigned n=1; n<=300; ++n)
        {
            const float last = camera.velocity;
            camera.Update(++tick,0,{false,0,0,true});
            assert(camera.velocity >= 0 && std::abs(last-camera.velocity) <= 4.501f);
            if (n == (stride == 54 ? 30 : 16))
                assert(camera.velocity < .1f && x-camera.center <= 702);
        }
        assert(camera.center-stop <= (stride == 54 ? 600 : 181));
    }
    // Native neutral projection at the third braking tick used to give
    // up GO deceleration too early (747 mm of additional pan in 32 ticks).
    camera.Reset(0);
    for (unsigned n=1; n<=85; ++n)
    {
        camera.ObserveWalk(54.f*(n-1),54.f*n);
        camera.Update(n,0,{true,54.f,4932.f-54.f*n});
    }
    const float released = camera.center;
    for (unsigned n=1; n<=12; ++n)
        camera.Update(85+n,0,{false,n==3 ? .00012f : 0.f,342.f});
    assert(std::abs(camera.velocity)<.1f && std::abs(camera.center-released-297.f)<1.f);
    camera.Reset(0);
    for (unsigned tick=1; tick<=50; ++tick)
    {
        camera.Update(tick,0,{true,0,4000});
        assert(!camera.velocity && !camera.advanceTicks);
    }
    camera.Reset(0);
    for (unsigned tick=1; tick<=120; ++tick)
    {
        camera.ObserveCombat(980,tick);
        camera.Update(tick,0,{false,0,0,true});
        assert(camera.center == 0);
    }
    for (unsigned tick=121; tick<=250; ++tick)
    {
        camera.ObserveCombat(tick<140 ? 1250.f : 1040.f,tick);
        camera.Update(tick,0,{false,0,0,true});
    }
    assert(camera.center > 335 && camera.center < 355);
    camera.Reset(0);
    for (unsigned tick=1; tick<=110; ++tick)
    {
        const float step = tick <= 60 ? 54.f : -24.f;
        const float last = camera.velocity;
        camera.ObserveWalk(camera.reference,camera.reference+step);
        camera.Update(tick,0,{step>0,step,3500});
        assert(std::abs(last-camera.velocity) <= 4.501f);
        if (tick>60) assert(!camera.advanceTicks);
    }
    assert(camera.velocity <= 0);
    camera.Reset(0);
    for (unsigned tick=1; tick<=7; ++tick)
    {
        camera.ObservePose(tick*100.f,tick);
        camera.Update(tick,3000);
    }
    camera.Update(10,3000);
    assert(!camera.chasing && !camera.runTicks);
    camera.Reset(0);
    camera.ObserveWalk(0,600);
    assert(camera.Update(1)==0 && camera.center==0);
    camera.ObserveWalk(600,724);
    assert(std::abs(camera.Update(2)-1.5f)<.001f);
    assert(camera.Update(2)==0); // More than one publication cannot advance follow.
    camera.Reset(0);
    camera.ObserveWalk(9000,9024); // A settled walking position after native repositioning.
    assert(camera.Update(3)==1.5f); // A reference jump cannot instantly accelerate the pan.
    float previous=1.5f;
    for(uint64_t i=4;i<1000;++i)
    {
        const float step=camera.Update(i);
        if(std::abs(step)>HorizontalCameraFollow::kMaxStep || std::abs(step-previous)>1.501f)
            std::fprintf(stderr,"tick %llu step %.6f previous %.6f center %.6f reference %.6f\n",
                static_cast<unsigned long long>(i),step,previous,camera.center,camera.reference);
        assert(std::abs(step)<=HorizontalCameraFollow::kMaxStep && std::abs(step-previous)<=1.501f);
        previous=step;
    }
    assert(std::abs(camera.center-8324)<.01f);
    const float stable=camera.center;
    camera.ObserveWalk(-5000,-5000); // Selection/pose changes without walking do not re-anchor.
    assert(std::abs(camera.Update(1001))<.001f && std::abs(camera.center-stable)<.001f);
    camera.Reset(0);
    camera.ObserveWalk(0,-1100);
    assert(camera.Update(1002)==-1.5f);
    camera.Reset(42);
    assert(camera.Update(1003)==0 && camera.center==42);
    previous=0;
    for(uint64_t i=1004;i<1120;++i)
    {
        camera.ObserveWalk(camera.reference,(i<1040?5000.0f:-5000.0f));
        const float step=camera.Update(i);
        assert(std::abs(step)<=HorizontalCameraFollow::kMaxStep && std::abs(step-previous)<=1.501f);
        previous=step;
    }
    for(float angle : {0.0f,0.2f,-0.7f})
    {
        const float rx=std::cos(angle),rz=std::sin(angle);
        float x=rx*1234-rz*3000,z=rz*1234+rx*3000;
        tekken_force::ClampArenaDepth(x,z,0,0,rx,rz);
        assert(std::abs(x*rx+z*rz-1234)<.01f);
        assert(std::abs(-x*rz+z*rx-tekken_force::kArenaHalfDepth)<.01f);
    }
    camera.Reset(0);
    camera.ObserveCombat(2000,1); // A one-frame root spike is not tracking intent.
    camera.ObserveCombat(2000,1); // Repeated callbacks are still one sample.
    assert(camera.reference==0);
    camera.ObserveCombat(0,2);
    camera.ObserveCombat(0,3);
    assert(camera.reference==0);
    camera.ObserveCombat(2000,4);
    camera.ObserveCombat(2000,5); // Persistent committed displacement must stay visible.
    assert(camera.reference==2000);
    // Opponents making contact should not cause alternating root commits
    // to move the camera while the visible player remains inside the dead zone.
    camera.Reset(0);
    for (uint64_t tick = 1; tick <= 90; ++tick)
    {
        camera.ObservePose(400, tick);
        camera.ObserveCombat(tick % 8 < 4 ? 950.f : 500.f, tick);
        assert(camera.Update(tick) == 0);
    }
    camera.ObservePose(8000, 91);
    camera.ObserveCombat(500, 91);
    assert(camera.Update(91) == 0);
    for (uint64_t tick = 92; tick <= 190; ++tick)
    {
        camera.ObservePose(1600, tick);
        camera.ObserveCombat(1600, tick);
        assert(std::abs(camera.Update(tick)) <= HorizontalCameraFollow::kMaxStep);
    }
    assert(camera.center > 850 && camera.center <= 901);
    // A native run after a reversal must not leave the player offscreen.
    // Exercise both facings, including a stop and a return to walking.
    for (float direction : {-1.0f, 1.0f})
    {
        camera.Reset(0);
        float position = 0, lastStep = 0;
        for (uint64_t tick = 1; tick <= 240; ++tick)
        {
            if (tick <= 32) position -= direction * 48;
            else if (tick <= 96) position += direction * 110;
            camera.ObservePose(position, tick);
            if (tick % 12 == 0 || tick > 96) camera.ObserveWalk(camera.reference, position);
            const float step = camera.Update(tick, direction * 4000);
            assert(camera.Update(tick) == 0);
            assert(std::abs(step) <= HorizontalCameraFollow::kChaseStep);
            assert(std::abs(step - lastStep) <= HorizontalCameraFollow::kChaseAcceleration + .001f);
            if (tick <= 39) assert(!camera.chasing);
            if (tick == 80) assert(step * direction > HorizontalCameraFollow::kMaxStep);
            assert(std::abs(position - camera.center) < 2800);
            lastStep = step;
        }
        assert(!camera.chasing && std::abs(camera.velocity) < .01f);
        camera.ObserveWalk(position, position + direction * 48);
        assert(std::abs(camera.Update(241)) < 1.51f);
        camera.Reset(0);
        for (uint64_t tick = 1; tick <= 40; ++tick)
        {
            camera.ObserveCombat(direction * (tick % 2 ? 2000 : 2100), tick);
            camera.ObservePose(camera.reference, tick);
            camera.Update(tick, direction * 4000);
            assert(!camera.chasing);
        }
        camera.Reset(0);
        for (uint64_t tick = 1; tick <= 40; ++tick)
        {
            camera.ObserveCombat(direction * tick * 110, tick);
            camera.ObservePose(camera.reference, tick);
            camera.Update(tick, -direction * 4000);
            assert(!camera.chasing);
        }
    }
    // An endpoint beyond the other fighter must not tunnel through its body.
    using tekken_force::BodyTravelFraction;
    // A native entry cycle must never shift the player's stop point.
    for (float travel : {0.f, 74.f, 288.f, 419.f, 574.f, 0.f, -574.f})
    {
        tekken_force::BodyCore core{};
        core[0] = {{travel+150, 200}, 1300, 288};
        core[1] = {{travel, 175}, 984, 360};
        tekken_force::AnchorBodyCore(core);
        assert(core[0].offset.x == 150 && core[0].offset.z == 25);
        assert(core[1].offset.x == 0 && core[1].offset.z == 0);
        assert(core[1].radius == 360 && core[0].height == 1300);
        const auto step = BodyTravelFraction({-800,0},{1000,0},core,{0,0},core);
        assert(std::abs(step*1800-80) < .01f);
    }
    {
        // A blocked attack had a 536 mm common offset. Keep the 288 mm
        // lean even when a later frame carries the torso beyond 900 mm.
        tekken_force::BodyCore lunge{};
        lunge[0] = {{1016,-80},815,288};
        lunge[1] = {{728,-62},674,360};
        tekken_force::AnchorBodyCore(lunge);
        assert(lunge[0].offset.x == 288 && lunge[0].offset.z == -18);
        assert(lunge[1].offset.x == 0 && lunge[1].offset.z == 0);
        lunge[0].offset = {1000,0};
        lunge[1] = {};
        tekken_force::AnchorBodyCore(lunge);
        assert(!lunge[0].radius);
    }
    // Stage 15 boss approach. A stopped walk recentered by 897 mm
    // without an input, hit or change of stance.
    using tekken_force::CarryWalkLead;
    for (int side : {-1, 1})
    {
        const float lead = side*84.4f;
        assert(CarryWalkLead({0,0}, {lead,0}, {1,0}, side, side*944.f));
        assert(CarryWalkLead({0,0}, {0,lead}, {0,1}, side, side*944.f));
        assert(!CarryWalkLead({0,0}, {lead,0}, {1,0}, -side, side*944.f));
        assert(!CarryWalkLead({0,0}, {lead,0}, {1,0}, side, -side*944.f));
        assert(!CarryWalkLead({0,0}, {lead,0}, {1,0}, side, side*420.f));
        assert(!CarryWalkLead({0,0}, {lead*2,0}, {1,0}, side, side*944.f));
    }
    // Miguel turns toward the extra fighter, emptyEdge tick 881.
    for (int sign : {-1,1})
    {
        using tekken_force::FloorPoint;
        using tekken_force::WalkEntryPoint;
        const FloorPoint right{.99808f,-.06198f};
        const FloorPoint offset{sign*66.65f,-sign*103.72f};
        const auto entry = WalkEntryPoint({},offset,right,sign,sign*1967.92f);
        assert(std::abs(entry.x*right.x+entry.z*right.z-sign*72.95f)<.02f);
        assert(std::abs(entry.x*right.z-entry.z*right.x)<.01f);
        assert(WalkEntryPoint({},offset,right,-sign,sign*1967.f).x==0);
        assert(WalkEntryPoint({},offset,right,sign,sign*420.f).x==0);
        assert(WalkEntryPoint({},{sign*121.f,0},{1,0},sign,sign*945.f).x==0);
        assert(WalkEntryPoint({},{sign*75.f,200},{1,0},sign,sign*945.f).x==0);
    }
    using tekken_force::RecenteredRoot;
    assert(RecenteredRoot({11674, -315}, {11674, -315}, {10777, -368}, true));
    assert(!RecenteredRoot({11674, -315}, {11674, -315}, {10777, -368}, false));
    assert(!RecenteredRoot({11674, -315}, {10780, -368}, {10777, -368}, true));
    // Relocking mid-dash must not shift the root under the moving pose.
    assert(RecenteredRoot({17760, -1973}, {16771, -1902}, {15863, -1869}, true));
    assert(!RecenteredRoot({9473, 0}, {10128, 0}, {10133, 0}, true));
    assert(!RecenteredRoot({0, 0}, {0, 0}, {180, 0}, true));
    assert(RecenteredRoot({0, 0}, {0, 500}, {0, 4900}, false));
    assert(!RecenteredRoot({0, 0}, {0, 4800}, {0, 4900}, false));
    const auto stride = tekken_force::PoseStep({100, 40}, {215, 12});
    assert(stride.x == 215 && stride.z == 12);
    const auto poseStep = tekken_force::PoseStep({100, 40}, {-500, 840});
    assert(std::abs(poseStep.x + 8) < .001f && std::abs(poseStep.z - 184) < .001f);
    assert(std::abs(BodyTravelFraction({-900, 0}, {900, 0}, {0, 0}) - 480.0f / 1800.0f) < .0001f);
    assert(BodyTravelFraction({-420, 0}, {-390, 0}, {0, 0}) == 0);
    assert(BodyTravelFraction({-419, 0}, {-450, 0}, {0, 0}) == 1);
    assert(BodyTravelFraction({-420, 0}, {-420, 24}, {0, 0}) == 1);
    assert(BodyTravelFraction({-900, 421}, {900, 421}, {0, 0}) == 1);
    const tekken_force::BodyCore leaning{{{{130, 0}, 1000, 360}, {}}};
    const tekken_force::BodyCore standing{{{{0, 0}, 1000, 360}, {}}};
    const tekken_force::BodyCore airborne{{{{0, 0}, 1800, 360}, {}}};
    // Final walk publication against a rising defender. Relative X/Z from
    // shortLaunch05 tick 5239, with the accepted player pose at the origin.
    const tekken_force::BodyCore walker{{{{-21.64f,4.64f},1345.26f,288}, {{0,0},1009.07f,360}}};
    const tekken_force::BodyCore rising{{{{-106.90f,5},1377.13f,288}, {{0,0},1035.61f,360}}};
    const tekken_force::FloorPoint defender{691.85f,-197.60f};
    assert(BodyTravelFraction({0,0},{80.42f,-34.45f},walker,defender,rising) < .01f);
    assert(BodyTravelFraction({0,0},{-40,17},walker,defender,rising) == 1.f);

    // The leading torso collides earlier than the root, including during a dash.
    assert(std::abs(BodyTravelFraction({-1200, 0}, {300, 0}, leaning, {0, 0}, standing) -
                    350.0f / 1500.0f) < .0001f);
    assert(BodyTravelFraction({-900, 0}, {-800, 0}, leaning, {0, 0}, airborne) == 1);
    // A lean can create a core overlap without moving either fighter's root.
    assert(tekken_force::BodySeparation({-750, 0}, leaning, {0, 0}, standing, {1, 0}) == 100);
    assert(tekken_force::BodySeparation({-850, 0}, leaning, {0, 0}, standing, {1, 0}) == 0);
    // A stationary pose can start inside a leaning opponent even after a sweep.
    using tekken_force::ClearEnemyPose;
    using tekken_force::FloorPoint;
    const auto open = [](FloorPoint p) { return p; };
    // shortLaunchRelease04 at 2313. The slot beside the locked opponent
    // moved back into the player on return to neutral before any input.
    const tekken_force::BodyCore restingPlayer{{{{-36.08f,12.35f},1368.51f,288},{{0,0},1033.89f,360}}};
    const tekken_force::BodyCore guardCore{{{{-5.92f,55.97f},1343.94f,288},{{0,0},990.f,360}}};
    const FloorPoint neutralPose{6946.94f,-917.45f}, guardPose{6245.07f,-763.03f};
    assert(tekken_force::BodySeparation(neutralPose,restingPlayer,guardPose,guardCore,{-1,0}) < .02f);
    assert(BodyTravelFraction(guardPose,{6395.28f,-880.34f},guardCore,neutralPose,restingPlayer) < .01f);
    for (float sign : {-1.f,1.f})
    {
        // shortLaunchWalk03, tick 1253. The next stride can take up this
        // lead, without pulling the model back 14.5 mm at walk entry.
        const FloorPoint right{sign*.99808f,-.06198f};
        const FloorPoint root{sign*-6850.76f,260.59f}, shown{sign*-6836.4f,257.75f};
        auto goal = tekken_force::PursuitGoal(root,shown,right,1,880.f);
        assert(std::abs((goal.x-shown.x)*right.x + (goal.z-shown.z)*right.z) < .01f);
        assert(tekken_force::PursuitGoal(root,shown,right,-1,880.f).x == root.x);
        assert(tekken_force::PursuitGoal(root,shown,right,0,880.f).x == root.x);
        assert(tekken_force::PursuitGoal(root,shown,right,1,0.f).x == root.x);
        assert(tekken_force::PursuitGoal(root,{root.x+sign*121.f,root.z},right,1,880.f).x == root.x);
    }
    // shortLaunchRelease05 at 2002. The old facing produces a reverse
    // 5.08 mm first stride even at full body contact. The next offset
    // is a delta from the consumed sample and remains available.
    for (float side : {-1.f,1.f})
    {
        using tekken_force::AttackExitStride;
        const FloorPoint right{.99808f,-.06198f};
        const FloorPoint turn{side*-5.0917f,side*-.0576f};
        const int input = int(side);
        const auto held = AttackExitStride(turn,right,input,side*418.f);
        assert(held.x == 0 && held.z == 0);
        const FloorPoint next{side*5.116f,side*-.604f};
        assert(AttackExitStride(next,right,input,side*418.f).x == next.x);
        assert(AttackExitStride(turn,right,-input,side*418.f).x == turn.x);
        assert(AttackExitStride(turn,right,0,side*418.f).x == turn.x);
        assert(AttackExitStride(turn,right,input,0).x == turn.x);
    }

    // shortLaunchPrecision01, tick 5851. The lock returns next tick.
    const FloorPoint endAttack{10945.11f,-98.80f}, dashStart{10913.87f,-103.34f};
    const FloorPoint tulipRight{.99808f,-.06198f};
    assert(tekken_force::HoldDashLead(endAttack,dashStart,tulipRight,1));
    assert(!tekken_force::HoldDashLead(endAttack,dashStart,tulipRight,-1));
    assert(!tekken_force::HoldDashLead(endAttack,dashStart,tulipRight,0));
    assert(!tekken_force::HoldDashLead(endAttack,{10954.f,-105.f},tulipRight,1));
    assert(!tekken_force::HoldDashLead(endAttack,{10600.f,-105.f},tulipRight,1));
    // walkThrow17 at 503. Holding away from a distant target after
    // a knockdown must not publish a 399 mm step into the crowd.
    for (int input : {-1,1})
    {
        const FloorPoint rise{-813.59f*input,655.15f}, blocked{-1212.44f*input,653.78f};
        assert(tekken_force::HoldRiseLead(rise,blocked,tulipRight,input));
        assert(!tekken_force::HoldRiseLead(rise,blocked,tulipRight,-input));
        assert(!tekken_force::HoldRiseLead(rise,blocked,tulipRight,0));
        assert(!tekken_force::HoldRiseLead(rise,rise,tulipRight,input));
        assert(!tekken_force::HoldRiseLead(rise,{-1800.f*input,654.f},tulipRight,input));
        auto p = rise;
        for (int step = 0; step < 13; ++step)
        {
            auto q = tekken_force::RecoverPose(p,blocked,[](FloorPoint v) { return v; },32.f);
            assert(std::hypot(q.x-p.x,q.z-p.z) < 32.01f);
            p = q;
        }
        assert(std::hypot(p.x-blocked.x,p.z-blocked.z) < .01f);
    }
    // walkThrow18. Spin frame 43 places the held opponent inside
    // a bystander even though Miguel himself has plenty of clearance.
    {
        using namespace tekken_force;
        BodyCore held{}, waiting{};
        held[1] = {{},871.f,360.f};
        waiting[1] = {{},970.f,360.f};
        const FloorPoint pivot{-1025,92}, guard{-670,-183};
        const auto clear = ClearEnemyPose(pivot,held,guard,waiting,[](FloorPoint p) { return p; },
                                          kBodyContactDistance);
        assert(std::hypot(clear.x-guard.x,clear.z-guard.z) > 250.f);
        assert(BodySeparation(pivot,held,clear,waiting,{1,0}) < .01f);
        const auto pinned = ClearEnemyPose(pivot,held,guard,waiting,[&](FloorPoint) { return guard; },
                                           kBodyContactDistance);
        assert(pinned.x == guard.x && pinned.z == guard.z);
        const FloorPoint rise{-719,648};
        assert(BlockedRise({-1162,647},rise,{-1119,647}));
        assert(!BlockedRise({-1162,647},rise,rise));
        assert(BlockedRise({-761,648},rise,{-731,648}));
        assert(!BlockedRise({-761,648},rise,{-719.5f,648}));
        assert(!BlockedRise({-2162,647},rise,{-1119,647}));
    }
    // shortLaunchGrip04, tick 3209. Neutral arrived at a change
    // of walk clip. The old continuation check let 42.35 mm through.
    assert(tekken_force::StopWalkStride(true,0,true));
    assert(!tekken_force::StopWalkStride(false,0,true));
    assert(!tekken_force::StopWalkStride(true,1,true));
    assert(!tekken_force::StopWalkStride(true,-1,true));
    assert(!tekken_force::StopWalkStride(true,0,false));

    // shortLaunchGrip09 tick 4836. The final step before relock
    // changed the published position by nearly 785 mm for one tick.
    {
        using namespace tekken_force;
        const FloorPoint shown{13166.31f,-668.54f},root{12679.53f,-53.25f};
        assert(KeepExitPose(true,true,shown,root));
        assert(!KeepExitPose(false,true,shown,root));
        assert(!KeepExitPose(true,false,shown,root));
        assert(!KeepExitPose(true,true,shown,shown));
        const BodyCore stance{{{{12.72f,-9.02f},1377.13f,288.f},{{},1040.82f,360.f}}};
        const BodyCore adjacent{{{{-44.48f,-79.29f},1329.39f,288.f},{{},988.04f,360.f}}};
        const FloorPoint near{13374.67f,18.63f};
        assert(BodySeparation(root,stance,near,adjacent,{1,0})>19.f);
        assert(BodySeparation(shown,stance,near,adjacent,{1,0})<.01f);
        // At tick 3955 the nearer guard has room to slide around
        // the next one without moving the player or the blocker.
        constexpr FloorPoint guard{17475.74f,-906.38f},back{16795.28f,-669.06f};
        constexpr FloorPoint away{-.9944f,-.1056f};
        const auto dir = GuardTangent(guard,back,away);
        assert(dir.x*away.x+dir.z*away.z > .4f);
        const FloorPoint end{guard.x+dir.x*4.f,guard.z+dir.z*4.f};
        assert(std::hypot(end.x-back.x,end.z-back.z) >= std::hypot(guard.x-back.x,guard.z-back.z));
        const FloorPoint player{18187.373f,-830.7137f};
        const BodyCore lean{{{{10.42f,-20.56f},1384.65f,288.f},{{},1049.09f,360.f}}};
        const BodyCore first{{{{13.95f,50.59f},1334.85f,288.f},{{},982.07f,360.f}}};
        const BodyCore next{{{{28.54f,44.96f},1328.56f,288.f},{{},976.f,360.f}}};
        const float push = BodySeparation(player,lean,guard,first,away);
        assert(push>1.f && push<2.f);
        const FloorPoint direct{guard.x+push*away.x,guard.z+push*away.z};
        assert(BodyTravelFraction(guard,direct,first,back,next)<1.f);
        const float slide = BodySeparation(player,lean,guard,first,dir);
        assert(slide>0.f && slide<=16.f);
        const FloorPoint around{guard.x+slide*dir.x,guard.z+slide*dir.z};
        assert(BodySeparation(player,lean,around,first,away)<.01f);
        assert(BodyTravelFraction(guard,around,first,back,next)>.99f);
    }
    // walkThrow26 tick 626 still leans right on the first Left.
    // On 839 the late contact sample is ahead of the earlier sweep.
    {
        using namespace tekken_force;
        constexpr FloorPoint right{.99808f,-.06198f};
        assert(AgainstWalk({-1066.49f,119.42f},{-1063.16f,116.31f},right,-1));
        assert(AgainstWalk({-708.94f,651.50f},{-715.57f,651.47f},right,1));
        assert(!AgainstWalk({-708.94f,651.50f},{-715.57f,651.47f},right,-1));
        assert(!AgainstWalk({0,0},{-49,0},right,1));
        assert(!AgainstWalk({0,0},{-6,0},right,0));
        // walkThrow38 at 1543 and walkThrow39 at 792.
        assert(AgainstWalk({-1055.69f,108.93f},{-1051.61f,104.90f},right,IdleDirection(0,-1,0)));
        assert(!IdleDirection(0,1,1) && IdleDirection(-1,1,0)==-1);
        assert(AgainstWalk({-713.63f,651.48f},{-721.14f,651.44f},right,1));
        assert(HoldRiseLead({-800.68f,653.32f},{-801.27f,656.95f},right,1));
    }
    // shortLaunchGrip05 at 3546 and 3582. A release between steering
    // and publication used to allow the last 36.7 mm of the cycle.
    for (int sign : {-1,1})
    {
        using namespace tekken_force;
        assert(CommittedWalkIntent(sign,0,0) == 0);
        assert(CommittedWalkIntent(sign,-sign,0) == sign);
        assert(CommittedWalkIntent(0,sign,0) == 0);
        assert(CommittedWalkIntent(sign,0,sign) == sign);
        // Ticks 2384 and 5599. The displayed lead at contact should
        // neither unwind on release nor survive a hit or a large push.
        const FloorPoint at{4099.2f*sign,-1063.79f}, root{4086.09f*sign,-1062.97f};
        assert(HoldStoppedPose(true,true,at,root));
        assert(!HoldStoppedPose(false,true,at,root));
        assert(!HoldStoppedPose(true,false,at,root));
        assert(!HoldStoppedPose(true,true,at,{4000.f*sign,root.z}));
    }
    // X+A stays together mid-spin and the landing has no residual
    // shift. A mirrored grab rotates the release correction as a unit.
    {
        using namespace tekken_force;
        for (float sign : {-1.f,1.f})
        {
            const FloorPoint at{900.f*sign,0};
            assert(std::abs(MiguelGripEase({},at,4).x-184.f*sign)<.01f);
            assert(MiguelGripEase({},at,33).x == 0);
            const auto release = MiguelGripEase({},at,64);
            assert(std::abs(release.x-120.f*sign)<.01f && std::abs(release.z-96.f*sign)<.01f);
            assert(MiguelGripEase({},at,68).x == 0.f);
        }
        GripJoints joints{};
        const auto balls = GripVolumes(joints);
        const FloorPoint axis{1.f,0.f};
        assert(GripClearance(balls,balls,{438,0},axis,false) == 0);
        assert(GripClearance(balls,balls,{338,0},axis,false) == 100);
        assert(GripClearance(balls,balls,{500,0},axis,true) > 0);
        assert(GripClearance(balls,balls,{338,1200},axis,true) == 0);
        assert(GuardYield(400.f,0.f)==120.f);
        assert(GuardYield(0.f,160.f)==112.f);
        assert(GuardYield(0.f,25.f)==0.f);
        // walkThrow32 at 469 needed a little more than 560 mm.
        assert(GuardYield(605.f,490.f)==605.f);
        assert(GuardYield(950.f,590.f)==640.f);
    }
    // Miguel X+A, sampled relative to the reaching shoulder. Repeat
    // facing the opposite way, with the exact same contact distances.
    {
        using namespace tekken_force::grip;
        for (float side : {-1.f,1.f})
        {
            auto point = [side](float x,float y,float z) { return Point{x*side,y,z*side}; };
            const Torso distant{point(1200,0,0),point(1200,400,0),point(1200,600,0)};
            auto check = [&](unsigned frame,Point elbow,Point wrist,Point guard,Point other,float radius)
            {
                Point bend{},target{};
                assert(Reach(frame,false,{},elbow,wrist,{},guard,other,bend,target,distant));
                assert(std::abs(Length(bend)-Length(elbow)) < .01f);
                assert(std::abs(Length(target-bend)-Length(wrist-elbow)) < .01f);
                assert(std::abs(Length(target-guard)-radius) < .01f);
                // Closest point on the defender's upper arm to the wrist.
                const auto axis = Unit(other-guard);
                const auto nearArm = guard + axis*std::clamp(Dot(target-guard,axis),0.f,Length(other-guard));
                assert(Length(target-nearArm) >= 166.f);
                assert(!Reach(frame,false,{},bend,target,{},guard,other,bend,target,distant));
                assert(!Reach(62,false,{},elbow,wrist,{},guard,other,bend,target,distant));
            };
            check(1,point(-286,-131,-72),point(-455,-118,-252),point(-386,-59,-165),point(-203,-276,-263),173.f);
            check(2,point(-270,-176,-18),point(-431,-134,-201),point(-504,-64,-283),point(-346,-291,-399),184.f);
            check(13,point(-202,-107,227),point(-333,-180,31),point(-439,-191,51),point(-571,-422,188),172.f);
            check(32,point(-44,-234,-217),point(172,-181,-326),point(143,-165,-417),point(-64,-338,-549),172.f);
            // Recorded transfer, cheek contact and both supporting
            // arm passes. Keep the hand seated without stretching it.
            auto press = [&](unsigned frame,bool support,Point elbow,Point wrist,Point palm,Torso torso)
            {
                Point bend{},target{};
                const auto hand = palm-wrist;
                const auto far = point(1200,0,0);
                assert(Reach(frame,support,{},elbow,wrist,hand,far,far,bend,target,torso));
                assert(std::abs(Length(bend)-Length(elbow))<.01f);
                assert(std::abs(Length(target-bend)-Length(wrist-elbow))<.01f);
                assert(Length(ToPoint(target,torso.hip,torso.chest))>=286.f);
                assert(Length(ToPoint(target,torso.chest,torso.head))>=205.f);
                assert(Length(target-torso.head)>=220.f);
                const auto seated = SeatPalm(target,hand,torso,far,far);
                assert(Touching(target+seated,torso,far,far));
                assert(std::abs(Length(seated)-Length(hand))<.01f);
                assert(Dot(Unit(seated),Unit(hand))>.94f);
                if (support) assert(Length(seated-hand)<.01f);
                else assert(Length(seated-hand)>1.f);
            };
            press(4,false,point(-197,-239,89),point(-329,-141,-96),point(-354,-28,-148),
                  {point(-762,-420,-135),point(-680,-77,-100),point(-608,86,-84)});
            press(5,false,point(-189,-220,141),point(-304,-153,-67),point(-316,-52,-143),
                  {point(-718,-428,-112),point(-622,-90,-81),point(-542,70,-72)});
            press(6,false,point(-185,-187,187),point(-287,-164,-37),point(-293,-81,-132),
                  {point(-657,-436,-108),point(-548,-102,-82),point(-461,53,-81)});
            press(39,false,point(95,-149,-270),point(337,-164,-319),point(402,-137,-424),
                  {point(857,-465,-421),point(614,-241,-308),point(502,-159,-200)});
            press(17,true,point(-269,-79,-159),point(-474,29,-246),point(-596,60,-243),
                  {point(-952,-140,-209),point(-721,118,-194),point(-598,241,-165)});
            press(48,true,point(297,-113,55),point(493,20,-16),point(576,112,-40),
                  {point(1083,-152,-132),point(786,34,-106),point(658,124,-41)});
            assert(!GripWindow(1,true) && !GripWindow(40,false) && !GripWindow(52,true));
        }
        const Torso body{{0,0,0},{0,500,0},{0,700,0}};
        assert(Touching({0,300,270},body,{},{0,100,0}));
        assert(!Touching({0,300,300},body,{},{0,100,0}));
        Point a{},b{};
        assert(!Reach(1,false,{},{},{},{},{},{},a,b,{}));
        assert(!Reach(2,false,{},{},{},{},{},{},a,b,{}));
        const Basis parent{Point{0,0,-2},Point{0,2,0},Point{2,0,0}};
        Basis local{};
        assert(Relative(parent,parent,local));
        assert(local[0].x==1.f && local[1].y==1.f && local[2].z==1.f);
        assert(!Relative(parent,{},local));
    }
    // A missed entrance must clear the spin and meet its idle origin.
    for (float side : {-1.f,1.f})
    {
        const FloorPoint base{500,-90}, strike{base.x+side*1040.f,base.z};
        const auto hit = tekken_force::ThrowEntryPose(base,strike,12);
        assert(hit.x == strike.x && hit.z == strike.z);
        auto previous = hit;
        for (unsigned f = 13; f <= 26; ++f)
        {
            auto p = tekken_force::ThrowEntryPose(base,{base.x+side*2200.f,base.z},f);
            assert(std::abs(p.x-previous.x) <= 120.f && side*(p.x-previous.x) <= 0.f);
            previous = p;
        }
        assert(previous.x == base.x);
    }
    // Both actors retain their authored offsets on the same floor during
    // the hold. The origin is independent of the side and stage angle.
    for (float sign : {-1.f,1.f})
    {
        using tekken_force::MiguelThrowOffset;
        const FloorPoint p{-2651.f,175.f}, other{p.x+sign*1469.f,p.z-110.f};
        for (unsigned f=1; f<=65; ++f)
        {
            const auto a = MiguelThrowOffset(p,other,f,false);
            const auto b = MiguelThrowOffset(p,other,f,true);
            assert(std::hypot(p.x+a.x-other.x-b.x,p.z+a.z-other.z-b.z) < .001f);
            if (f == 1) assert(std::abs(std::hypot(a.x,a.z)-889.f) < .01f);
        }
        assert(MiguelThrowOffset(p,other,65,false).x == 0);
        assert(std::abs(MiguelThrowOffset(p,other,76,true).x + sign*734.5f) < .01f);
        assert(MiguelThrowOffset(p,other,87,true).x == 0);
        assert(MiguelThrowOffset(p,other,0,true).x == 0);
        assert(MiguelThrowOffset(p,p,33,false).x == 0);
    }
    using tekken_force::MiguelReleaseFloor;
    assert(!MiguelReleaseFloor(12,"Mt_rpk_n",65));
    assert(!MiguelReleaseFloor(12,"Mt_rpk_n",68));
    assert(MiguelReleaseFloor(12,"Mt_rpk_n",72));
    assert(MiguelReleaseFloor(12,"Mt_rpk_n",125));
    assert(MiguelReleaseFloor(12,"Mt_rpk_n",150));
    assert(!MiguelReleaseFloor(12,"Mt_rpk_y",100));
    assert(!MiguelReleaseFloor(14,"Mt_rpk_n",125));
    // walkThrow11, tick 1665. The blocker moves and an old absolute
    // animation sample would jump 230 mm despite a step of only 8 mm.
    const FloorPoint release{-1152,10};
    const auto next = tekken_force::MiguelReleaseStep(release,{-980,163},{-987,168});
    assert(next.x == -1159 && next.z == 15);
    assert(tekken_force::MiguelReleaseStep(release,{-980,163},{-700,163}).x == release.x);
    using tekken_force::RecoveryFloor;
    assert(RecoveryFloor(5,false,false));
    assert(RecoveryFloor(14,false,false));
    assert(RecoveryFloor(20,false,false));
    assert(RecoveryFloor(3,false,false));
    assert(!RecoveryFloor(3,true,false));
    assert(!RecoveryFloor(3,false,true));
    // shortLaunchRelease03 at GO. The last attack continues for
    // seven ticks after KO. The wider Classic lane keeps this native pose.
    FloorPoint finisher{531,-1639};
    tekken_force::ClampArenaDepth(finisher.x,finisher.z,0,0,.99808f,-.06198f);
    assert(finisher.x == 531 && finisher.z == -1639);
    // shortLaunchRelease02, tick 4597. A 1,256 mm gap appeared when
    // a blocking attacker leaned back during Jun's launch.
    const FloorPoint falling{9580.17f,-1244.03f}, landing{10291.48f,-208.67f};
    const auto fall = tekken_force::RecoverFall(falling,landing,19,open);
    assert(std::abs(std::hypot(fall.x-falling.x,fall.z-falling.z)-120.f) < .01f);
    assert(tekken_force::RecoverFall({0,0},{250,0},1,open).x == 250);
    assert(tekken_force::RecoverFall({0,0},{400,0},2,open).x == 150);
    const auto blocked = tekken_force::RecoverFall({0,0},{0,500},9,[](FloorPoint p) {
        return p.x == 0.f ? FloorPoint{} : p;
    });
    assert(blocked.z > 0 && std::hypot(blocked.x,blocked.z) <= 120.01f);
    assert(RecoveryFloor(2,false,false));
    assert(!RecoveryFloor(2,true,false));
    assert(!RecoveryFloor(5,false,true));
    assert(!RecoveryFloor(12,false,false));
    // Attack-to-walk handoffs at the arena edge and beside another
    // opponent. These are measured endpoints from shortLaunch07.
    // The old visible attack origin was 1,132 mm beyond the Tulip band.
    FloorPoint lungeAtEdge{-6186,-1652};
    tekken_force::ClampArenaDepth(lungeAtEdge.x,lungeAtEdge.z,0,0,.99808f,-.06198f);
    assert(lungeAtEdge.x == -6186 && lungeAtEdge.z == -1652);
    const auto edgeStep = tekken_force::RecoverPose({-6186,-1652},{-6116,-522},open);
    assert(std::abs(std::hypot(edgeStep.x+6186,edgeStep.z+1652)-120.f) < .01f);
    const FloorPoint begin{14355,-1616}, goal{13328,-937}, obstacle{14248,-905};
    auto cursor = begin;
    for (int tick=0; tick<16; ++tick)
    {
        const auto step = tekken_force::RecoverPose(cursor,goal,[&](FloorPoint proposed) {
            const float f = BodyTravelFraction(cursor,proposed,obstacle,718.f);
            return FloorPoint{std::lerp(cursor.x,proposed.x,f),std::lerp(cursor.z,proposed.z,f)};
        });
        assert(std::hypot(step.x-cursor.x,step.z-cursor.z) <= 120.01f);
        assert(std::hypot(step.x-obstacle.x,step.z-obstacle.z) >= 717.99f);
        cursor = step;
    }
    assert(std::hypot(cursor.x-goal.x,cursor.z-goal.z) < .01f);
    const auto correction = ClearEnemyPose({-750, 0}, leaning, {0, 0}, standing, open);
    assert(correction.x == 100 && correction.z == 0);
    assert(ClearEnemyPose({-750, 0}, leaning, correction, standing, open).x == 100);
    assert(ClearEnemyPose({0, 0}, standing, {-750, 0}, leaning, open).x == -850);
    assert(ClearEnemyPose({-500, 0}, leaning, {0, 0}, standing, open).x == 120);
    assert(ClearEnemyPose({-750, 0}, leaning, {0, 0}, airborne, open).x == 0);
    // A neighbor blocks the direct path and the arena edge blocks one side.
    const auto slide = ClearEnemyPose({-800, 0}, leaning, {0, 0}, standing,
        [](FloorPoint p) { return p.z < 0 ? p : FloorPoint{}; });
    assert(slide.z < 0 && slide.x > 0);
    assert(tekken_force::BodySeparation({-800, 0}, leaning, slide, standing, {1,0}) < 1);
    // Guard lean pins a defender against two others. A removed actor is ignored.
    struct Actor { tekken_force::BodyCore core; };
    const std::array<Actor,5> actors{{{leaning}, {standing}, {standing}, {standing}, {standing}}};
    const std::array<bool,5> active{true,true,true,true,false};
    const std::array<FloorPoint,5> starts{{{-780,0},{0,0},{720,0},{1440,0},{2160,0}}};
    auto crowd = starts;
    const auto edge = [](FloorPoint p) { return FloorPoint{std::min(1460.f,p.x),p.z}; };
    assert(!tekken_force::SlideCrowd(crowd, starts, actors, active, 1, {70,0}, edge));
    assert(crowd[1].x == 0 && crowd[2].x == 720 && crowd[3].x == 1440);
    assert(tekken_force::SlideCrowd(crowd, starts, actors, active, 1, {70,0}, open));
    assert(crowd[0].x == -780 && crowd[1].x == 70 && crowd[2].x == 790 &&
           crowd[3].x == 1510 && crowd[4].x == 2160);
    assert(!tekken_force::SlideCrowd(crowd, starts, actors, active, 1, {121,0}, open));
    assert(!tekken_force::SlideCrowd(crowd, starts, actors, active, 1, {0,0}, open));
    // shortLaunchRelease05 at 3778. Jun's low attack loses the last
    // hit shape while the defender is beyond the depth limit. Yield
    // only the attacking pose, retaining the roots and other fighters.
    {
        std::array<Actor,4> group{};
        group[0].core = {{{{-108.01f,-250.08f},897.99f,288},{{0,0},736.77f,360}}};
        group[1].core = {{{{-39.14f,46.98f},1318.23f,288},{{0,0},965.83f,360}}};
        group[2].core = {{{{-87.44f,-106.12f},1366.21f,288},{{0,0},1045.86f,360}}};
        group[3].core = {{{{-128.38f,-29.87f},1258.98f,288},{{0,0},936.04f,360}}};
        const std::array<FloorPoint,4> shown{{{2836.90f,-295.02f},{2402.93f,-1099.24f},
                                             {3717.42f,42.28f},{4272.51f,-907.39f}}};
        const auto tulip = [](FloorPoint p) {
            tekken_force::ClampArenaDepth(p.x,p.z,0,0,.99808f,-.06198f);
            return p;
        };
        const auto at = tekken_force::LimitAttackPose(shown,shown[0],group,{true,true,true,true},tulip);
        const auto clearance = [&](FloorPoint p) {
            const auto& chest = group[0].core[0];
            const auto& hip = group[1].core[1];
            return std::hypot(p.x+chest.offset.x-shown[1].x,p.z+chest.offset.z-shown[1].z) -
                tekken_force::HorizontalContactRadius(chest,hip);
        };
        assert(std::abs(clearance(shown[0])+1.54f) < .02f);
        assert(clearance(at) >= -.01f && std::hypot(at.x-shown[0].x,at.z-shown[0].z) < 1.6f);
    }
    // Jun's turning attack in arena 15, wave 4. Reuse the post-defender
    // samples at ticks 19342 and 19343 and repeat from the other side.
    for (float sign : {-1.f,1.f})
    {
        for (bool first : {true,false})
        {
            std::array<Actor,3> pair{};
            auto& p = pair[0].core;
            auto& e = pair[1].core;
            p[0] = {{sign*(first?261.93f:171.67f),first?-108.77f:-193.28f},first?811.68f:916.05f,288};
            p[1] = {{0,0},first?663.47f:725.45f,360};
            e[0] = {{sign*(first?-96.63f:-76.99f),first?39.9f:41.46f},first?1371.93f:1375.06f,288};
            e[1] = {{0,0},first?1029.33f:1027.53f,360};
            const FloorPoint from{sign*27790.9f,-175.8f};
            const FloorPoint other{sign*(first?28194.04f:28369.54f),first?-778.93f:-827.5f};
            const std::array<FloorPoint,3> poses{from,other,from};
            const auto gap = [&](FloorPoint at) {
                return std::hypot(other.x-at.x-p[0].offset.x,other.z-at.z-p[0].offset.z) -
                    tekken_force::HorizontalContactRadius(p[0],e[1]);
            };
            assert(std::abs(gap(from)+(first?96.2f:25.3f)) < .1f);
            const auto fixed = tekken_force::LimitAttackPose(poses,from,pair,{true,true,false},open);
            assert(gap(fixed) > -.01f);
            assert(std::hypot(fixed.x-from.x,fixed.z-from.z) <= 120.01f);
            assert(poses[0].x == from.x && poses[1].z == other.z);
        }
    }
    // The player cannot yield through a third fighter. With both
    // directions pinned, leave the residual rather than cross either body.
    const std::array<Actor,3> pinnedActors{{{standing},{standing},{standing}}};
    for (float side : {-1.f,1.f})
    {
        const std::array<FloorPoint,3> pinned{{{0,0},{side*600,0},{-side*720,0}}};
        const auto limited = tekken_force::LimitAttackPose(pinned,pinned[0],pinnedActors,
            {true,true,true},open);
        assert(std::hypot(limited.x,limited.z) <= 120.01f);
        assert(std::hypot(limited.x-pinned[2].x,limited.z) >= 719.99f);
        const auto released = tekken_force::LimitAttackPose(pinned,pinned[0],pinnedActors,
            {true,true,false},open);
        assert(std::abs(released.x + side*120.f) < .01f && released.z == 0);
        // Even when two fighters overlap, the entire pass shares one budget.
        const std::array<FloorPoint,3> corner{{{0,0},{side*660,0},{0,side*480}}};
        const auto shared = tekken_force::LimitAttackPose(corner,corner[0],pinnedActors,
            {true,true,true},open);
        // The second direction starts at the first corrected point.
        const float second = std::hypot(shared.x + side*60.f,shared.z);
        assert(side*shared.z < -59.f && std::abs(second - 60.f) < .01f);
        assert(std::hypot(shared.x,shared.z) <= 120.01f);
        // A lunge already spent 170 of the 180 mm model step.
        const auto spent = tekken_force::LimitAttackPose(pinned,{side*170,0},pinnedActors,
            {true,true,false},open);
        assert(std::hypot(spent.x-side*170,spent.z) <= 180.01f);
        assert(spent.x*side < 0);
        const auto band = [](FloorPoint p) {
            tekken_force::ClampArenaDepth(p.x,p.z,0,0,1,0);
            return p;
        };
        const std::array<FloorPoint,3> edgePos{{{0,tekken_force::kArenaHalfDepth*side},{130,(tekken_force::kArenaHalfDepth-695)*side},{0,0}}};
        const auto bounded = tekken_force::LimitAttackPose(edgePos,edgePos[0],pinnedActors,
            {true,true,false},band);
        assert(bounded.z == tekken_force::kArenaHalfDepth*side && bounded.x < 0 && bounded.x >= -120.01f);
        assert(std::hypot(bounded.x-130,bounded.z-(tekken_force::kArenaHalfDepth-695)*side) >= 719.99f);
    }
    // shortLaunchPrecision01, tick 5233. A counterhit pins Jun
    // between a rising enemy and the attacker at its correction cap.
    {
        std::array<Actor,3> bodies{};
        bodies[0].core = {{{{225.91f,-135.04f},1169.16f,288},{{},995.84f,360}}};
        bodies[1].core = {{{{-218.73f,-251.7f},2148.74f,288},{{},2261.63f,360}}};
        bodies[2].core = {{{{-95.25f,-67.34f},1307.f,288},{{},975.87f,360}}};
        const std::array<FloorPoint,3> poses{{{11893.92f,-54.45f},{11473.31f,-64.06f},{12731.38f,-97.36f}}};
        auto initial = poses;
        initial[2] = {12611.54f,-91.22f};
        const auto gap = [&](FloorPoint player) {
            return tekken_force::BodySeparation(poses[2],bodies[2].core,player,bodies[0].core,{-1,0});
        };
        const auto partial = tekken_force::LimitAttackPose(poses,poses[0],bodies,{true,true,true},open);
        assert(gap(partial) > 40.f);
        auto next = poses;
        tekken_force::ResolveAttackPose(next,initial,poses[0],bodies,{true,true,true},open);
        assert(gap(next[0]) < .01f);
        assert(next[2].x == poses[2].x && next[2].z == poses[2].z);
        assert(std::abs((next[0].x-poses[0].x)-(next[1].x-poses[1].x)) < .01f);
        assert(std::hypot(next[0].x-poses[0].x,next[0].z-poses[0].z) < 45.f);
        initial[1].x += 120.f;
        next = poses;
        tekken_force::ResolveAttackPose(next,initial,poses[0],bodies,{true,true,true},open);
        assert(next[0].x == partial.x && next[0].z == partial.z && next[1].x == poses[1].x);
    }
    // shortLaunchPrecision03, tick 4167. The torso turns just as
    // the previous pose reaches its step limit beside the depth edge.
    {
        std::array<Actor,2> pair{};
        pair[0].core = {{{{126.14f,-264.85f},772.02f,288},{{},640.25f,360}}};
        pair[1].core = {{{{24.27f,69.41f},1390.33f,288},{{},1038.86f,360}}};
        const std::array<FloorPoint,2> points{{{16429.42f,-1145.76f},{16266.56f,-1912.51f}}};
        const FloorPoint before{16438.385f,-1325.537f};
        const auto fixed = tekken_force::LimitAttackPose(points,before,pair,{true,true},[](FloorPoint p) {
            tekken_force::ClampArenaDepth(p.x,p.z,0,0,.99808f,-.06198f);
            return p;
        });
        assert(std::hypot(fixed.x-before.x,fixed.z-before.z) <= 180.01f);
        assert(tekken_force::BodySeparation(points[1],pair[1].core,fixed,pair[0].core,{0,1}) < 1.f);
    }
    // pcRoute01, tick 9635. The defender already moved 120 mm and
    // the player is touching another fighter behind her. Check both sides.
    for (float side : {-1.f,1.f})
    {
        std::array<Actor,3> bodies{};
        bodies[0].core = {{{{257.74f*side,52.27f},944.88f,288},{{},760.17f,360}}};
        bodies[1].core = {{{{9.27f*side,-52.48f},1328.68f,288},{{},976.14f,360}}};
        bodies[2].core = {{{{-14.69f*side,3.94f},611.48f,288},{{},290.f,360}}};
        const std::array<FloorPoint,3> poses{{{19734.34f*side,-1543.f},
            {19085.85f*side,-1316.70f},{20452.14f*side,-1589.75f}}};
        const FloorPoint prior{19744.78f*side,-1548.81f};
        auto initial = poses;
        initial[2] = {20332.4f*side,-1581.95f};
        auto next = poses;
        const auto overlap = [&](const auto& points) {
            return tekken_force::BodySeparation(points[2],bodies[2].core,points[0],
                bodies[0].core,{-side,0});
        };
        assert(overlap(poses) > 14.f);
        tekken_force::ResolveAttackPose(next,initial,prior,bodies,{true,true,true},open);
        assert(overlap(next) < .01f && next[2].x == poses[2].x && next[2].z == poses[2].z);
        assert(std::abs((next[0].x-poses[0].x)-(next[1].x-poses[1].x)) < .01f);
        assert(std::abs((next[0].z-poses[0].z)-(next[1].z-poses[1].z)) < .01f);
        assert(std::hypot(next[0].x-poses[0].x,next[0].z-poses[0].z) < 15.f);
        // No room left behind. A failed group shift changes nobody.
        initial[1].x += 120.f*side;
        next = poses;
        tekken_force::ResolveAttackPose(next,initial,prior,bodies,{true,true,true},open);
        assert(next[0].x == poses[0].x && next[1].x == poses[1].x && next[2].x == poses[2].x);
    }
    // A tight crowd can leave only a sideways path open.
    const auto sideways = ClearEnemyPose({-844,0}, leaning, {0,0}, standing,
        [](FloorPoint p) { return p.x == 0 ? p : FloorPoint{}; });
    assert(sideways.x == 0 && std::abs(sideways.z) <= tekken_force::kPoseLimit);
    assert(std::hypot(714.f, sideways.z) >= 719.99f);
    // At the depth boundary a diagonal correction loses its depth component.
    // The remaining horizontal move must still clear the two 360 mm spheres.
    const auto boundary = [](FloorPoint p) { return FloorPoint{p.x, std::min(p.z, 900.f)}; };
    for (float sign : {-1.f, 1.f})
    {
        const FloorPoint player{-sign * 130, 205};
        const auto corrected = ClearEnemyPose(player, standing, {0,900}, standing, boundary);
        assert(corrected.z == 900 && sign * corrected.x > 0);
        assert(std::hypot(corrected.x - player.x, corrected.z - player.z) >= 719.99f);
        assert(std::abs(corrected.x) <= tekken_force::kPoseLimit);
    }
    std::puts("PASS dead zone, bounded camera acceleration, idle reference, once-per-tick follow and floor band");
}
