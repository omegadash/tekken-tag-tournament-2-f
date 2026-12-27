// Host-side checks for the imported SLUS-00402 encounter scripts.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../src/runtime/kernel/classic_ai.h"
#include "../src/runtime/kernel/classic_boss.h"
#include <cassert>
#include "../src/runtime/kernel/classic_stride.h"
#include "../src/runtime/kernel/tekken_force_arena.h"
using tekken_force::classic::RouteBoss;
namespace gateChecks {
using namespace tekken_force::classic;
static_assert(GateRegion(8,1,11,1,"Km_lk00F",30,0x80400000) == 2);
static_assert(GateRegion(8,1,11,3,"Km_lk00F",30,0x80400000) == 2);
static_assert(GateRegion(8,3,13,1,"He_Gosyouha",25,0x80400000) == 2);
static_assert(GateRegion(8,3,13,2,"He_Gosyouha",25,0x80400000) == 8);
static_assert(GateRegion(8,3,13,1,"He_Gosyouha",25,0x80600000) == 8);
static_assert(GateRegion(8,3,13,1,"He_Gosyouha",25,0x90000000) == 8);
static_assert(GateRegion(8,3,13,1,"He_Gosyouha",25,0x80440000) == 8);
static_assert(GateRegion(9,3,13,1,"He_Gosyouha",25,0x80400000) == 2);
static_assert(GateRegion(9,3,13,2,"He_Gosyouha",25,0x80400000) == 9);
static_assert(GateRegion(9,1,11,1,"Km_lk00F",30,0x80400000) == 9);
static_assert(GateRegion(8,1,43,1,"Km_lk00F",30,0x80400000) == 8);
static_assert(GateRegion(8,1,11,1,"Km_lk00F",35,0x80400000) == 8);
static_assert(GateRegion(9,0,2,3,"Re_lk00F",30,0x80400000) == 8);
static_assert(GateRegion(9,0,2,3,"Re_lk00F",30,0x80440000) == 9);
static_assert(GateRegion(9,0,2,1,"Re_lk00F",30,0x80400000) == 9);
static_assert(GateRegion(12,1,11,2,"Km_t_slpX",5,0x80400000) == 9);
static_assert(GateRegion(0,1,11,4,"Km_t_slk",12,0x80400000) == 5);
static_assert(GateRegion(0,1,43,4,"Km_t_slk",12,0x80400000) == 0);
static_assert(GateRegion(8,3,13,2,"He_Gosyouha",25,0x80400000,true) == 9);
static_assert(GateRegion(8,3,13,2,"He_Gosyouha",25,0x80600000,true) == 8);
static_assert(GateRegion(8,3,13,2,"He_Gosyouha",25,0x90000000,true) == 8);
static_assert(GateRegion(12,4,56,5,"Bv_kamikaze",25,0x80400000) == 4);
static_assert(GateRegion(12,4,56,5,"Bv_kamikaze",25,0x90000000) == 12);
static_assert(GateRegion(12,4,56,5,"Bv_kamikaze",25,0x80440000) == 12);
static_assert(GateRegion(12,4,56,5,"Bv_kamikaze",25,0x80600000) == 12);
static_assert(GateRegion(12,4,13,5,"Bv_kamikaze",25,0x80400000) == 12);
static_assert(PalmStartup(1,"He_Gosyouha") && PalmStartup(12,"He_Gosyouha"));
static_assert(!PalmStartup(0,"He_Gosyouha") && !PalmStartup(13,"He_Gosyouha"));
static_assert(!PalmStartup(5,"He_shoryu2w") && !PalmStartup(6,""));
static_assert(GatePoseFacing(3,13,0xc000,697,697,-261000));
static_assert(GatePoseFacing(4,56,0x4006,720,719,-186000));
static_assert(!GatePoseFacing(3,13,0xc000,694,695,480000));
static_assert(!GatePoseFacing(4,56,0x4006,720,821,-180000));
static_assert(!GatePoseFacing(4,56,0x4006,720,611,-180000));
static_assert(!GatePoseFacing(4,56,0x6008,720,720,-180000));
static_assert(!GatePoseFacing(3,9,0xc000,697,697,-261000));
static_assert(!GatePoseFacing(3,13,0xc000,1200,1200,-261000));
static_assert(!GatePoseFacing(4,56,0x4006,0,0,-1));
static_assert(ResetPalm(0xc000,1859,true,false) && ResetPalm(0xc000,840,false,true));
static_assert(!ResetPalm(0xc000,1859,false,false) && !ResetPalm(0xc000,1141,true,false));
static_assert(!ResetPalm(0x8000,1859,true,true));
constexpr bool postRisePalm = ResetPalm(0xc000,694,true,false,true);
static_assert(postRisePalm && !ResetPalm(0xc000,694,false,false,true));
static_assert(!ResetPalm(0x8000,694,true,false,true));
static_assert(GateRegion(8,3,13,4,"He_Gosyouha",25,0x80400000,postRisePalm) == 9);
static_assert(GateRegion(8,3,13,4,"He_Gosyouha",25,0x80600000,postRisePalm) == 8);
static_assert(GateRegion(8,3,13,4,"He_Gosyouha",25,0x80440000,postRisePalm) == 8);
static_assert(GateSetup(0,2,1,0x8000,true,718) == 107 && !GateSetup(0,2,1,0x8000,false,718));
static_assert(GateSetup(2,9,0,0,false,0) == 34 && !GateSetup(2,6,0,0,false,0));
static_assert(GateSetup(3,13,1,0xc000,true,1859) == 37);
static_assert(GateSetup(3,13,2,0xc000,true,704) == 29 && !GateSetup(3,13,2,0xc000,false,704));
static_assert(!GateSetup(3,13,2,0x8000,true,704) && !GateSetup(3,9,2,0xc000,true,704));
static_assert(GateSetup(3,13,1,0xc000,true,1859,76) == 37);
static_assert(GateSetup(3,13,2,0xc000,true,704,80) == 29);
static_assert(GateSetup(3,13,3,0xc000,true,694,129) == 6);
static_assert(!GateSetup(3,13,3,0xc000,false,694,129));
static_assert(JinLink(2,9,0x400a,2,true,708,-206,1));
static_assert(!JinLink(2,9,0x400a,2,false,708,-206,1));
static_assert(!JinLink(2,9,0x400a,2,true,708,-206,-1));
static_assert(!JinLink(2,9,0x400a,2,true,712,-241,1));
static_assert(!JinLink(2,9,0x400a,2,true,821,206,1));
static_assert(!JinLink(2,9,0x400a,3,true,708,-206,1));
static_assert(!JinLink(2,6,0x400a,2,true,708,-206,1));
static_assert(JinRecovery(2,9,1,0xc006,true,157) && !JinRecovery(2,9,1,0xc006,true,158));
static_assert(JinRecovery(2,9,2,0x400a,true,82) && !JinRecovery(2,9,2,0x400a,true,83));
static_assert(!JinRecovery(2,9,2,0x400a,false,49));
static_assert(GateCommand(2,9,3,0xc006,713,0x8000) == 0x4006);
static_assert(GateRegion(4,2,9,2,"Jz_t_slpF",10,0x80400000) == 3);
static_assert(GateRegion(4,2,9,2,"Jz_t_slpF",10,0x90000000) == 4);
static_assert(!JinRecovery(2,9,1,0xc006,false,45) && !JinRecovery(2,9,2,0xc006,true,45));
static_assert(GateTurn(0,2,10,2) && !GateTurn(0,1,10,2) && !GateTurn(0,2,9,2));
static_assert(GateTurn(4,1,0) && GateTurn(3,1,10));
static_assert(GateTurn(4,2,0));
static_assert(!GateTurn(3,0,10) && !GateTurn(3,1,9) && !GateTurn(2,1,20));
static_assert(GateTurn(2,2,10,9) && !GateTurn(2,1,9,9));
static_assert(!GateTurn(2,0,12,9) && !GateTurn(2,1,15,6));
static_assert(BearLink(1,11,0x4002,1,true,1238,95,1));
static_assert(!BearLink(1,11,0x4002,1,true,1301,95,1));
static_assert(!BearLink(1,11,0x4002,1,true,1120,181,1));
static_assert(!BearLink(1,11,0x4002,1,true,1120,-181,1));
static_assert(!BearLink(1,11,0x4002,1,true,1120,0,-1));
static_assert(!BearLink(1,11,0x4002,1,false,1120,0,1));
static_assert(!BearLink(1,11,0x4002,2,true,1120,0,1));
static_assert(!BearLink(1,43,0x4002,1,true,1120,0,1));
static_assert(!BearLink(1,11,0x8002,1,true,1120,0,1));
static_assert(GateCommand(0,2,0,0x8000,700,0x8000) == 0x8000);
static_assert(GateCommand(0,2,1,0x8000,700,0x8000) == 0x2002);
static_assert(GateCommand(2,9,3,0xc006,860,0x8000) == 0x4002);
static_assert(GateCommand(0,2,3,0x2002,700,0x4000) == 0x1000);
static_assert(GateCommand(1,11,1,0x1008,905,0x4002) == 0x4002);
static_assert(GateCommand(1,11,2,0x4002,1116,0x8000) == 0x1008);
static_assert(GateCommand(1,11,3,0x1008,1080,0x4002) == 0x1002);
static_assert(GateCommand(1,11,4,0x1002,890,0x8000) == 0x2002);
static_assert(GateCommand(1,43,2,0x4002,1000,0x8000) == 0x8000);
static_assert(GateCommand(2,9,1,0xc006,860,0x8000) == 0x400a);
static_assert(GateCommand(3,13,2,0xc000,702,0x400a) == 0xc000);
static_assert(GateCommand(3,13,2,0xc000,1161,0x400a) == 0x400a);
static_assert(GateCommand(3,13,2,0xc000,702,0x8000) == 0x8000);
static_assert(DoctorPressure(3659,0x4006,false,720,1) == 3659);
static_assert(DoctorPressure(3659,0x4006,true,720,3) == 3650);
static_assert(DoctorPressure(3659,0x4006,false,720,3) == 3659);
static_assert(DoctorPressure(3659,0x4006,false,1190,3) == 3659);
static_assert(DoctorPressure(3659,0x4006,false,720,4) == 3659);
static_assert(GateStarter(0,2,0) && GateStarter(1,11,0) && GateStarter(2,9,0));
static_assert(!GateStarter(0,2,1) && !GateStarter(1,43,0) && !GateStarter(3,13,0));
static_assert(OpeningPalm(3,13,0,0,2045) && OpeningPalm(3,13,0,-540,1820));
static_assert(!OpeningPalm(3,13,1,0,2045) && !OpeningPalm(3,13,0,541,2045));
static_assert(!OpeningPalm(3,13,0,0,2051) && !OpeningPalm(3,13,0,0,1536));
static_assert(!OpeningPalm(3,11,0,0,2045) && !OpeningPalm(2,13,0,0,2045));
static_assert(PalmStep(0) == 0 && PalmStep(13) == 0);
static_assert([] {
    float travel = 0;
    for (unsigned age = 1; age <= 12; ++age) travel += PalmStep(age);
    return travel == 636.f;
}());
static_assert(DoctorPressure(336,0x6008,true,721) == 3650);
static_assert(DoctorPressure(336,0x6008,false,721) == 336);
static_assert(DoctorPressure(3659,0x6008,true,1201) == 3659);
static_assert(DoctorPressure(336,0x4006,true,721) == 336);
static_assert(DoctorAdvance(30,775,420) == 5 && DoctorAdvance(30,1200,0) == 30);
static_assert(DoctorAdvance(30,-500,0) == 0 && DoctorAdvance(30,1200,-541) == 0);
}
static_assert(RouteBoss(9,0).fighter == 0 && RouteBoss(9,1).fighter == 5);
static_assert(RouteBoss(9,2).fighter == 6 && RouteBoss(9,3).fighter == 13);
static_assert(RouteBoss(42,0).fighter == 22 && RouteBoss(42,1).fighter == 14);
static_assert(RouteBoss(43,0).fighter == 11 && RouteBoss(11,0).fighter == 43);
static_assert(RouteBoss(36,2).fighter == 6 && RouteBoss(36,4).fighter == 56);
static_assert(RouteBoss(14,0).fighter == 15 && RouteBoss(14,1).fighter == 0);
#include <cstdio>
#include "../src/runtime/kernel/tekken_force_stage.h"

namespace {
using namespace tekken_force;
constexpr uint32_t HP(unsigned value) { return value << 16; }
constexpr uint32_t life = HP(130);
constexpr unsigned boss = 1u << Stage::bossSlot;

static_assert(RouteBoss(47,0).fighter == RouteBoss(1,0).fighter);
static_assert(RouteBoss(9,5).fighter == -1);

void CheckRoute(const Run& run, int fighter, int costume)
{
    const auto opponent = RouteBoss(fighter,run.chapter,costume);
    assert(opponent.fighter >= 0 && opponent.fighter < 59);
    assert(opponent.costume == 0 || opponent.costume == 1);
    if (run.chapter == 4)
        assert(opponent.fighter == 56 && opponent.costume == 0 && run.initialProgress == 3);
    if (fighter >= 59)
    {
        const auto fallback = RouteBoss(9,run.chapter,costume);
        assert(opponent.fighter == fallback.fighter && opponent.costume == fallback.costume);
    }

    const auto& pace = classic::Pace(run.difficulty,run.chapter);
    assert(pace.chainLimit && pace.offTarget <= 4096);
    assert(pace.chainRoll[0] <= 4096 && pace.chainRoll[1] <= 4096);
    classic::CpuClock lead, partner;
    lead.Start(pace);
    partner.Start(pace);
    // At long range one decision consumes one tick. Check the opening
    // plus all four refill choices, including release of the other CPU.
    assert(lead.delay == pace.delay[0]);
    for (unsigned draw = 0; draw < 4; ++draw)
    {
        const unsigned wait = lead.delay;
        assert(wait && wait < run.entryFrames);
        for (unsigned tick = 1; tick <= wait; ++tick)
        {
            lead.Tick(false,tick,2500.f,false,false,false);
            assert(lead.CanStart(pace,true,0) == (tick == wait));
        }
        lead.Strike(pace,draw,partner);
        assert(lead.strikes == draw+1 && lead.delay == pace.base + pace.delay[draw]);
        assert(lead.delay && lead.delay < run.entryFrames);
        assert(partner.partnerDelay == int(pace.partnerDelay) && partner.partnerHold == int(pace.partnerHold));
        assert(pace.partnerHold <= pace.partnerDelay && pace.partnerDelay < run.entryFrames);
        for (unsigned tick = 1; tick <= pace.partnerDelay; ++tick)
        {
            partner.Tick(true,tick,2500.f,false,false,false);
            assert(!partner.CanStart(pace,true,0));
        }
        partner.Tick(true,pace.partnerDelay+1,2500.f,false,false,false);
        assert(partner.partnerDelay == -1 && partner.partnerHold == -1);
    }
}

void TestStride()
{
    assert(classic::WalkDelta(48,0,0,false));
    assert(classic::WalkDelta(53,51,1,true));
    assert(classic::WalkDelta(53,-51,-1,true));
    assert(!classic::WalkDelta(53,-51,1,true));
    assert(!classic::WalkDelta(53,51,1,false));
    assert(!classic::WalkDelta(53,51,0,true));
    assert(!classic::WalkDelta(57,57,1,true));
    classic::DepthTap tap;
    assert(!tap.Sample(0,-1,true));
    assert(!tap.Sample(4,-1,true));
    assert(tap.Sample(5,0,true) == -1);
    assert(tap.Sample(5,0,true) == -1);
    assert(tap.Sample(13,0,true) == -1);
    assert(!tap.Sample(14,0,true));
    assert(!tap.Sample(16,1,true));
    assert(!tap.Crouch(25) && tap.Crouch(26));
    assert(!tap.Sample(27,0,true)); // A held direction keeps crouch/jump.
    assert(!tap.Crouch(27));
    assert(!tap.Sample(29,1,false));
    assert(!tap.Crouch(39));
    assert(!tap.Sample(30,1,true));
    assert(!tap.Sample(31,0,true)); // Direction consumed in an attack.
    assert(!tap.Sample(32,1,true));
    assert(tap.Sample(36,0,true) == 1);
    assert(!tap.Sample(37,0,false));
    assert(!tap.Sample(38,0,true));
    // Expanded, first nine moving ticks of 283 and 285. Each input is
    // the target's floor position relative to the player's starting point.
    // Recompute the bearing using the simulated player, on both sides.
    const auto stepArc = [](int direction, const FloorPoint (&targets)[9], float x, float z)
    {
        for (float sign : {1.f,-1.f})
        {
            classic::LateralStride step;
            FloorPoint player{};
            unsigned tick = 0;
            for (const auto target : targets)
            {
                const float speed = step.Step(++tick,direction,7);
                assert(step.Step(tick,direction,7) == speed && step.frame == tick);
                const float dx = sign*target.x-player.x, dz = -target.z-player.z;
                assert(step.Track(7,sign*dx,std::hypot(dx,dz)));
                auto axis = StepAxis(dx,dz,1,0);
                step.Turn(axis.x,axis.z,sign);
                assert(axis.z > 0.f);
                player.x += direction*speed*axis.x;
                player.z += direction*speed*axis.z;
            }
            assert(std::hypot(player.x-sign*x,player.z+z) < 3.f);
            assert(!step.Track(8,1200,1250)); // Replacement or manual cycle.
            assert(!step.Track(7,-1200,1250)); // Crossed the player.
            assert(!step.Track(7,200,1250)); // Almost entirely in depth.
            step.Step(10,direction,7);
            assert(!step.Track(7,1200,1250)); // Held strafe.
            assert(step.Step(11,direction,7) == 24.f);
            step.Step(14,direction,8);
            assert(step.Track(8,1200,1250) && step.frame == 1);
        }
    };
    stepArc(-1,{{4200,1039},{4183,1022},{4156,995},{4122,965},{4085,934},
                {4047,902},{4010,871},{3979,845},{3955,849}},39,732);
    stepArc(-1,{{1175,245},{1188,247},{1204,251},{1216,253},{1226,255},
                {1233,257},{1235,257},{1235,257},{1235,257}},178,697);
    stepArc(1,{{3468,-190},{3364,-184},{3260,-179},{3158,-173},{3015,-166},
               {2901,-159},{2799,-154},{2727,-150},{2661,-147}},154,-633);
    classic::LateralStride side;
    float travel = 0;
    for (int t=1; t<=9; ++t) travel += side.Step(t,-1);
    assert(std::abs(travel-730) < 10);
    travel = 0;
    for (int t=10; t<=18; ++t) travel += side.Step(t,1);
    assert(std::abs(travel-650) < 10);
    side.Step(19,1);
    assert(side.Step(20,1)==24);
    assert(side.Step(22,1)==38);
    for (float sign : {1.f,-1.f})
    {
        float x=0, z=0;
        for (unsigned tick=1; tick<=9; ++tick)
        {
            const float speed = side.Step(tick,-1);
            float dx = -.253f*sign, dz = -.9675f;
            side.Turn(dx,dz,sign);
            assert(std::abs(std::hypot(dx,dz)-1.f)<.001f);
            x += dx*speed;
            z -= dz*speed;
        }
        assert(std::abs(x*sign-39)<15 && std::abs(z-732)<15);
    }

    for (bool doubleTap : {false,true})
    {
        classic::AdvanceStride pace;
        Stage stage;
        float along = 0;
        unsigned tick = 0;
        while (!stage.active && tick < 70)
        {
            stage.Tick(along,0,life,0,{});
            ++tick;
            if (stage.active) break;
            if (!doubleTap || tick <= 6 || tick > 11)
                along += pace.Step(tick, doubleTap && tick > 11);
            if (!doubleTap && tick == 10) assert(std::abs(along - 391) < 3);
            if (!doubleTap && tick == 20) assert(std::abs(along - 657) < 3);
        }
        assert(tick == (doubleTap ? 31 : 52));
        assert(std::abs(stage.scroll - (doubleTap ? 1620 : 1555)) <= 10);
        assert(pace.Step(tick + 2, false) == 5);
        assert(pace.Step(tick + 3, true) == 20);
    }
}

void TestCameraAndFirstGate()
{
    Stage s;
    Run{}.Enter(s, -800);
    assert(s.frames == 3600 && s.phase == Phase::Advance && !s.scroll);
    s.Camera(-800, 0);
    s.Camera(30, 0);
    assert(s.scroll == 0);
    s.Camera(300, 0);
    assert(s.scroll == 90);
    s.Camera(s.scroll + 300, 2000);
    assert(s.scroll == 160);
    s.scroll = 1535;
    s.Tick(1535, 0, life, 0, {});
    assert(!s.active && s.cursor == 0);
    s.Tick(1566, 0, life, 0, {});
    assert(s.scroll == 1540 && s.mode == 1 && s.wait == -1 && s.cursor == 3);
    assert(s.active == 1 && s.spawned == 1 && s.actors[0].along == -800 + 1540 + 5000);

    // An HP change earns points once. A KO earns time immediately, but the
    // gate stays closed until the guest reports removal of the fallen actor.
    s.Tick(5000, 0, life, 0, {HP(10)});
    assert(s.scroll == 1540 && s.score == 50 && !s.spawned);
    s.Tick(5000, 0, life, 0, {HP(10)});
    assert(s.score == 50 && !s.defeated);
    s.Tick(5000, 0, life, 0, {});
    assert(s.score == 150 && s.defeated == 1 && s.active && s.wait == -1);
    assert(s.frames == 61*60 + 59 && s.timeGain == 2);
    s.Tick(5000, 0, life, 0, {});
    assert(s.score == 150 && s.defeated == 1 && s.frames == 61*60 + 58);
    s.Tick(5000, 0, life, 1, {});
    assert(!s.active && !s.wait && !s.mode && s.cursor == 4 && s.scroll == 1540);

    // Locked scroll. Published walk strides and attack lunges obey the
    // same limits, including the wider foreground/background travel.
    float x = 9000, z = 0;
    s.Constrain(x,z);
    assert(x == s.scroll + 2886);
    x = -9000; z = -3000;
    s.Constrain(x,z);
    assert(z == -2200 && x == s.scroll - 3468 + 710);
    x = 9000; z = 3200;
    s.Constrain(x,z);
    assert(z == 2300 && x == s.scroll + 2886 + 756);
    s.SetMode(2);
    s.Camera(1540 + 900, 0);
    s.Camera(1540 - 1500, 0);
    assert(s.scroll == 1540);
    s.Camera(1540 + 1000, 0);
    assert(s.scroll == 1565);
    s.Camera(100000, 0);
    assert(s.scroll == 1540 + 5000);
    s.Camera(-100000, 0);
    assert(s.scroll == 1540 - 5000);
}

void TestStreamAndClock()
{
    Run run;
    run.chapter = 3;
    Stage s;
    run.Enter(s, 0);
    assert(s.sequence == 33 && s.wait == 4 && s.active == 1);
    assert(s.scroll == 680 && s.actors[0].along == 5680 && s.mode == 1);
    float x = 5680, z = 0;
    s.Constrain(x,z,true);
    assert(x == 4173);
    x = -1027;
    z = -3000;
    s.Constrain(x,z);
    assert(z == -2026 && x == -1027);
    auto last = s;
    last.scroll = 30940;
    x = 35036;
    z = 0;
    last.Constrain(x,z,true);
    assert(x == 33835);
    last.Constrain(x,z);
    assert(x == 29635 + 2175 + 915);
    Stage doctor;
    Run underground;
    underground.chapter = 4;
    underground.Enter(doctor, -1000);
    assert(doctor.origin == 0 && !doctor.scroll && doctor.Boss());
    const auto& opponent = doctor.actors[Stage::bossSlot];
    assert(opponent.along == 1617 && opponent.depth == -36 && opponent.life == HP(250));
    s.Tick(300, 0, life, 0, {HP(20)});
    assert(s.sequence == 34 && s.spawned == 8 && s.active == 9);
    s.Tick(300, 0, life, 0, {HP(20), 0, 0, HP(20)});
    assert(s.sequence == 34 && !s.spawned && s.wait == 4 && s.scroll == 680);
    for (int i = 1; i <= 4; ++i)
    {
        s.Tick(300, 0, life, 1, {0, 0, 0, HP(20)});
        assert(s.sequence == 34 + i && s.spawned == 1 && s.active == 9);
        assert(s.wait == 4 - i && s.scroll == 680);
    }
    assert(!s.mode && s.defeated == 4 && s.score == 800);
    s.scroll = 2048;
    s.Tick(2048, 0, life, 9, {});
    assert(s.sequence == -1 && !s.active && !s.spawned);

    for (int rank = 0; rank < 4; ++rank)
    {
        s = {};
        s.frames = 612;
        s.Mob(5000, 0, rank, 0);
        s.Tick(0, 0, life, 1, {});
        assert(s.timeGain == 2u * (rank + 1));
        assert(s.frames == 659 + 60 * s.timeGain);
    }
    s = {};
    s.frames = 5939;
    s.score = 99999980;
    s.Mob(5000, 0, 3, 0);
    s.Tick(0, 0, life, 1, {});
    assert(s.frames == 5940 && s.score == 99999990);
}

void TestFood()
{
    Stage s;
    s.food[0] = {1000, -1200, true};
    assert(s.Collect(1000, -1200, 0, true) == 0);
    assert(s.Collect(1000, -1200, HP(60), false) == HP(60));
    assert(s.Collect(1501, -1200, HP(60), true) == HP(60));
    assert(s.Collect(1000, -1701, HP(60), true) == HP(60));
    assert(s.Collect(1500, -1700, HP(60), true) == HP(110));
    assert(!s.food[0].live && s.eating == 60 && s.eatX == 1000 && s.eatZ == -1200);
    assert(s.Collect(1000, -1200, HP(110), true) == HP(110));
    for (int i = 0; i < 60; ++i) s.Tick(0, 0, life, 0, {});
    assert(!s.eating);
    s.food[0] = {0, 0, true};
    s.food[1] = {6000, 0, true};
    s.scroll = 5001;
    assert(s.Collect(6000, 0, HP(110), true) == life);
    assert(!s.food[0].live && !s.food[1].live);
}

void TestLossAndRetry()
{
    Stage s;
    Run run;
    run.Enter(s, 0);
    for (int tick = 1; tick < 3600; ++tick) s.Tick(0, 0, life, 0, {});
    assert(s.frames == 1 && !s.Finished());
    s.Tick(0, 0, life, 0, {});
    assert(s.phase == Phase::Lost && s.timedOut && !run.Reward(s));
    s.Tick(5000, 0, life, 0, {});
    assert(!s.frames && !s.scroll && !run.Advance(s, life));
    run.Enter(s, 0);
    assert(!s.timedOut && s.frames == 3600 && !s.Finished());
    s.Tick(0, 0, 0, 0, {});
    assert(s.phase == Phase::Lost && !s.timedOut);
}

// For a deterministic route, walk 300 units ahead of the camera and defeat
// each group on the following tick. This gives every stream time to reach
// its terminator and exercises the original order of same-position gates.
void PlayChapter(Run& run, bool last)
{
    constexpr unsigned ranks[][4] = {
        {51,5,0,0}, {71,11,4,0}, {48,16,4,2}, {63,17,6,4}, {0,0,0,0}
    };
    constexpr unsigned hp[][5] = {
        {15,20,25,30,130}, {20,25,30,40,150}, {20,25,30,40,170},
        {20,25,30,40,250}, {20,25,30,35,250}
    };
    constexpr int pickups[] = {5,5,5,6,0}, gates[] = {12,16,4,9,0};
    constexpr int rear[] = {5,10,0,0,0}, cursors[] = {82,101,22,39,0};
    constexpr unsigned targets[] = {2400,3000,3600,0,0};
    const int c = run.chapter;
    Stage s;
    run.Enter(s, -100);
    assert(s.chapter == c && s.arena == Stage::arenas[c]);
    assert(s.extra == (run.initialProgress == 3));
    static_assert(Stage::arenas[4] == 17 && Stage::arenas[4] != Stage::arenas[3]);
    assert(s.score == run.entryScore && s.frames == run.entryFrames);
    if (c == 4) assert(s.Boss() && s.frames == 3600 && s.actors[Stage::bossSlot].along == 2517);
    else
    {
        // Lose after scoring and re-enter with the original chapter snapshot.
        while (!s.active && !s.Finished()) s.Tick(s.scroll + 300, 0, life, 0, {});
        s.Tick(s.scroll, 0, life, s.active, {});
        assert(s.score > run.entryScore);
        s.Tick(s.scroll, 0, 0, 0, {});
        assert(!run.Advance(s, life) && !run.Reward(s));
        run.Enter(s, -100);
        assert(s.score == run.entryScore && s.frames == run.entryFrames && !s.defeated);
    }

    int meals = 0, stops = 0, behind = 0, lastStop = -1;
    unsigned seen[4]{}, score = run.entryScore, defeated = 0;
    for (int tick = 0; tick < 1024; ++tick)
    {
        assert(!s.Finished() && s.score == score && s.defeated == defeated);
        for (auto& f : s.food) if (f.live)
        {
            assert(s.Collect(f.x, f.z, HP(20), true) == HP(70));
            ++meals;
        }
        if (s.Boss()) break;
        // The Fortress opening holds a single gate for four removals.
        if (s.wait && s.cursor != lastStop)
        {
            ++stops;
            lastStop = s.cursor;
        }
        assert((s.active & ~9u) == 0 && s.spawned == s.active);
        for (unsigned i : {0u, 3u}) if (s.Active(i))
        {
            const auto& a = s.actors[i];
            assert(a.rank >= 0 && a.rank < 4 && a.life == HP(hp[c][a.rank]));
            assert(a.model == 0 || a.model == 1);
            assert(std::abs(a.along - s.origin - s.scroll) == 5000);
            if (a.along < s.origin + s.scroll) ++behind;
            ++seen[a.rank];
            ++defeated;
            score += hp[c][a.rank]*10;
        }
        // Equal projected stride on the banked Fortress floor.
        s.Tick(s.scroll + (c == 3 ? -400 : 300), 0, life, s.active, {});
    }
    for (unsigned i = 0; i < 4; ++i) assert(seen[i] == ranks[c][i]);
    assert(meals == pickups[c]);
    assert(stops == gates[c]);
    assert(behind == rear[c]);
    assert(s.cursor == cursors[c] && s.Boss() && s.active == boss);
    // A 90-unit stride crosses the final trigger at 30,780. Badlands
    // lacks the preceding camera lock. Fortress starts 680 units ahead.
    if (c < 4) assert(s.scroll == (c == 1 ? 30870 : c == 3 ? 30740 : 30780) &&
                      s.actors[Stage::bossSlot].along == s.origin + s.scroll + 4096);
    const auto& b = s.actors[Stage::bossSlot];
    assert(b.rank == 4 && b.life == HP(hp[c][4]));
    const unsigned before = s.frames;
    for (int i = 0; i < 119; ++i) s.Tick(s.scroll, 0, life, 0, {0, b.life});
    s.Tick(s.scroll, 0, life, 0, {});
    score += hp[c][4]*10;
    assert(s.score == score && s.defeated == defeated+1 && !s.Finished());
    s.Tick(s.scroll, 0, HP(81), boss, {});
    assert(s.phase == Phase::Clear && s.frames == before-120 && s.bossFrames == 120);
    assert(!run.Advance(s, life) && !s.resultTicks);
    const auto bonus = c < 3 ? targets[c]-120 : 0u;
    const auto time = std::min(5940u, before-120+bonus);
    for (int frame = 1; frame <= 121; ++frame)
    {
        s.Tick(s.scroll, 0, life, 0, {});
        if (frame == 30 && c < 4) score += (c+1)*5000;
        if (frame == 60) score += 8100;
        assert(s.score == score && s.frames == (frame < 120 ? before-120 : time));
        assert(s.CanContinue() == (frame >= 120 && !last));
    }
    assert(s.bonusTime == bonus && s.resultTicks == 120);
    const bool earned = last && run.initialProgress < 4;
    assert(run.Reward(s) == earned && !run.Reward(s));
    assert(!run.Advance(s, 0));
    assert(run.Advance(s, life) == !last);
    if (!last)
    {
        assert(run.chapter == c+1 && run.entryScore == score);
        assert(run.entryFrames == (c == 3 ? 3600 : time));
    }
}

void TestCampaigns()
{
    // Match ModelFighter and RegisterRoster's numeric input ranges. The
    // host cannot check which costume assets the guest actually exposes.
    unsigned settings = 0, campaigns = 0, chapters = 0;
    for (int fighter = 0; fighter < 63; ++fighter)
    for (int costume = 0; costume < 4; ++costume)
    for (auto difficulty : {Difficulty::Easy, Difficulty::Normal, Difficulty::Hard, Difficulty::VeryHard})
    {
        ++settings;
        Run run;
        run.difficulty = difficulty;
        unsigned visited = 0;
        for (unsigned progress = 0; progress <= 4; ++progress)
        {
            ++campaigns;
            run.Restart();
            assert(!run.chapter && !run.entryScore && run.entryFrames == 3600 && !run.awarded);
            const int last = progress == 3 ? 4 : 3;
            for (int c = 0; c <= last; ++c)
            {
                assert(run.chapter == c && run.difficulty == difficulty);
                assert(run.progress == progress && run.initialProgress == progress);
                CheckRoute(run,fighter,costume);
                PlayChapter(run,c == last);
                ++chapters;
                visited |= 1u << c;
            }
            assert(run.progress == std::min(4u, progress+1));
            assert(run.awarded == (progress < 4));
        }
        assert(visited == 0x1fu);
    }
    assert(settings == 1008 && campaigns == 5040 && chapters == 21168);
    std::printf("Classic Force host coverage: %u roster/costume/difficulty settings, "
                "%u campaigns, %u chapter visits.\n",settings,campaigns,chapters);
}
} // namespace

int main()
{
    TestCampaigns();
    TestStride();
    TestCameraAndFirstGate();
    TestStreamAndClock();
    TestFood();
    TestLossAndRetry();
    std::puts("Classic Force campaign checks passed.");
}
