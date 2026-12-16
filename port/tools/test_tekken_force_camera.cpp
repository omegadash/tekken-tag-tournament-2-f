#include "../src/runtime/kernel/tekken_force_camera_follow.h"
#include "../src/runtime/kernel/tekken_force_arena.h"
#include "../src/runtime/kernel/tekken_force_stage_hud.h"
#include <cassert>
#include <cmath>
#include <cstdio>

int main()
{
    using tekken_force::Phase;
    using tekken_force::Stage;
    using tekken_force::StageHud;
    assert(tekken_force::ForwardRun("sRUN__00F") && tekken_force::ForwardRun("sRUN__03F"));
    assert(!tekken_force::ForwardRun("sRUN__02B") && !tekken_force::ForwardRun("sRUN__02F_atk"));
    assert(StageHud{}.wave == 0);
    Stage stage;
    stage.Begin();
    assert(stage.active == 9 && stage.defeated == 0);
    for (unsigned wave = 0; wave < 4; ++wave)
    {
        assert(stage.wave == wave && !stage.Active(Stage::bossSlot));
        assert(stage.Tick(0, 2, false) == 0); // inactive boss cannot count
        if (wave >= 2)
        {
            assert(stage.Tick(0, 1, false) == 1);
            assert(stage.remaining == 0 && stage.active == 13);
        }
        assert(stage.Tick(-1000, stage.active, false) == 0);
        assert(stage.phase == Phase::Advance);
        assert(StageHud::From(stage, -3000, "").progress == 0);
        auto middle = StageHud::From(stage, 1250, "");
        assert(middle.progress == 50);
        middle.pickup = true;
        assert(middle.SameArtwork(StageHud::From(stage, 4000, "")));
        assert(StageHud::From(stage, 4000, "").progress == 100);
        assert(stage.Tick(-3000, 15, false) == 0);
        assert(stage.Tick(3499, 0, false) == 0);
        assert(stage.Tick(3500, 0, false) == (wave == 3 ? 2u : 13u));
    }
    assert(stage.Boss() && stage.defeated == 13);
    auto panel = StageHud::From(stage, 5000, "Eddy Gordo");
    assert(panel.wave == 5 && !panel.progress && panel.boss == "Eddy Gordo");
    assert(!panel.SameArtwork(StageHud::From(stage, 5000, "Nina Williams")));
    Stage simultaneous = stage;
    simultaneous.Tick(0, 2, true);
    assert(simultaneous.phase == Phase::Lost);
    assert(!panel.SameArtwork(StageHud::From(simultaneous, 5000, "Eddy Gordo")));
    stage.Tick(0, 2, false);
    assert(stage.phase == Phase::Clear && stage.defeated == 14 && stage.score == 4600);
    assert(stage.Tick(5000, 15, true) == 0 && stage.phase == Phase::Clear);
    {
        constexpr uint32_t full = 180u << 16;
        tekken_force::Run run;
        Stage next;
        assert(!run.Advance(next, full) && !run.Advance(simultaneous, full));
        assert(!run.Advance(stage, 0));
        assert(run.Enter(next, full) == full && next.arena == 46 && next.score == 0);
        assert(stage.CanContinue() && run.Advance(stage, 97u << 16));
        assert(!run.Advance(stage, full));
        next = stage;
        assert(run.Enter(next, full) == (127u << 16));
        assert(next.arena == 15 && next.score == 4600 && next.wave == 0);
        assert(next.active == 9 && !next.defeated && next.dropSlot == -1 && !next.Finished());
        next.Tick(0, 1, false);
        assert(next.score == 4700);
        next.Tick(0, 0, true);
        assert(next.phase == Phase::Lost && !next.CanContinue());
        assert(run.Enter(next, full) == full && next.score == 4600 && next.active == 9);
        for (int wave = 0; wave < 4; ++wave)
        {
            if (next.remaining) next.Tick(0, 1, false);
            next.Tick(0, next.active, false);
            next.Tick(4500, 0, false);
        }
        next.Tick(0, 2, false);
        assert(next.phase == Phase::Clear && next.score == 9200 && !next.CanContinue());
        assert(!StageHud::From(stage, 0, "").SameArtwork(StageHud::From(next, 0, "")));
        assert(run.Enter(next, full) == full && next.score == 4600 && next.defeated == 0);
        run = {};
        assert(run.Advance(stage, 165u << 16));
        assert(run.Enter(next, full) == full && next.score == 4600);
        // Preserve fractional life up to the exact 30 HP recovery boundary.
        constexpr uint32_t threshold = full - (30u << 16);
        for (uint32_t life : {threshold - 1, threshold, threshold + 1, full})
        {
            run = {};
            assert(run.Advance(stage, life));
            assert(run.Enter(next, full) == (life < threshold ? full - 1 : full));
            assert(!run.carriedLife && next.score == 4600);
        }
        run = {};
        assert(run.Enter(next, full) == full && next.score == 0 && next.arena == Stage::tulip);
        next.Tick(0, 1, false);
        assert(next.score == 100);
        next.Tick(0, 0, true);
        assert(next.phase == Phase::Lost && !next.CanContinue());
        assert(run.Enter(next, full) == full && next.arena == Stage::tulip);
        assert(next.score == 0 && next.defeated == 0 && next.active == 9 && !next.Finished());
    }
    stage = {};
    stage.Begin();
    assert(!stage.Finished() && stage.wave == 0 && !stage.defeated);
    stage.Tick(0, 9, false);
    stage.Tick(5000, 0, true);
    assert(stage.phase == Phase::Lost && stage.wave == 0);
    stage = {};
    stage.wave = 2;
    stage.Begin();
    // Simultaneous removals only consume the one queued reinforcement.
    assert(stage.Tick(0, 13, false) == 1 && stage.active == 1);
    assert(stage.defeated == 3 && stage.dropSlot == 3 && stage.score == 900);
    assert(stage.Tick(0, 12, false) == 0 && stage.defeated == 3);
    stage.Tick(0, 1, false);
    assert(stage.phase == Phase::Advance && stage.defeated == 4);

    using tekken_force::HorizontalCameraFollow;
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
    // Stage 15 boss approach. A stopped walk recentered by 897 mm
    // without an input, hit or change of stance.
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
