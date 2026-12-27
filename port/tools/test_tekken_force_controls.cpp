#include "../src/runtime/kernel/tekken_force_overlap.h"
#include "../src/runtime/kernel/tekken_force_controls.h"
#include "../src/runtime/kernel/tekken_force_focus.h"
#include "../src/runtime/kernel/classic_stride.h"
#include <cassert>
#include <cstdio>
#include <initializer_list>

using tekken_force::PlayerControls;
using tekken_force::TargetAction;

void TestFocus()
{
    using namespace tekken_force;
    Focus f;
    Candidates c{};
    c[0] = {1,-2400,0};
    auto decide = [&](TargetAction action=TargetAction::None, int x=0, bool safe=true) {
        f.Decide(c,action,false,safe,x,0,1);
        return f.selected.slot;
    };
    assert(decide()==0); // only arrival
    c[3]={2,660,0};
    for (int i=0;i<20;++i) assert(decide(TargetAction::None,-1)==0); // held Back
    c[3].recent=true;
    for (int i=0;i<120;++i) assert(decide(TargetAction::None,1)==0);
    assert(decide(TargetAction::Cycle,0,false)==0 && !f.pinned);
    assert(decide()==3 && f.pinned);
    assert(decide(TargetAction::Cycle)==0 && f.pinned);
    for (int i=0;i<60;++i) assert(decide(TargetAction::None,1)==0);
    c[0].generation=3; // reused actor address, new occupant
    assert(decide()==3 && !f.pinned);
    c[3]={};
    assert(decide(TargetAction::None,0,false)==-1);
    assert(decide()==0);
    f.Decide(c,TargetAction::Release,true,true,1,0,1);
    f.Decide(c,TargetAction::None,true,true,1,0,1);
    assert(!f.selected.generation);
    c[3]={4,700,0};
    assert(decide(TargetAction::Nearest,-1)==3 && f.pinned);
    c={};
    assert(decide()==-1 && !f.pinned);
    c[0]={5,700,0}; c[3]={6,-700,0};
    assert(decide()==0);
    for (int n=0;n<90;++n)
    {
        c[0].along=n%2 ? 705.f : 695.f;
        assert(decide()==0);
    }
    f={};
    assert(decide(TargetAction::None,-1)==3);
    c[0]={7,500,0,true}; c[3]={8,720,0};
    f={};
    assert(decide()==3);
    f = {};
    c[0] = {9,2600,0};
    c[3] = {10,-1300,0};
    f.selected = {0,9};
    f.AutoTurn(c,1,false);
    assert(f.selected.slot == 0);
    f.AutoTurn(c,1,true);
    assert(f.selected.slot == 3);
    c[0].along = 1100;
    for (int i=0;i<119;++i) f.AutoTurn(c,1,true);
    assert(f.selected.slot == 3);
    f.AutoTurn(c,1,true);
    assert(f.selected.slot == 0);
    f.pinned = true;
    c[3].along = -500;
    for (int i=0;i<121;++i) f.AutoTurn(c,1,true);
    assert(f.selected.slot == 0);
    // Fortress rank-two crossing. A close supporting partner almost
    // perpendicular to the player must not steal focus from the lead.
    f = {};
    c[0] = {11,1625.22f,105.19f};
    c[3] = {12,12.93f,1112.28f};
    f.selected = {0,11};
    f.AutoTurn(c,1,true,0);
    assert(f.selected.slot == 0 && !f.cooldown);
    f.AutoTurn(c,1,true,3);
    assert(f.selected.slot == 3 && f.cooldown == 120);
    c[3] = {};
    assert(decide()==0 && !f.cooldown);
    c[0].recent = true;
    c[3] = {13,-720,50};
    f.AutoTurn(c,1,true,0);
    assert(f.selected.slot == 0);
    assert(decide(TargetAction::Cycle)==3 && f.pinned);
    for (int direction : {-1,1})
    {
        classic::LateralStride stride;
        float lastDrift = 1;
        for (unsigned tick=1;tick<=22;++tick)
        {
            stride.Step(tick,direction,7);
            float x = -.8f*direction, z = .6f*direction;
            stride.Straighten(x,z,1,0);
            assert(std::abs(std::hypot(x,z)-1.f) < .001f && z*direction > 0);
            assert(std::abs(x) <= lastDrift);
            if (tick <= 9) assert(x == -.8f*direction);
            if (tick >= 18) assert(!x && z == direction);
            lastDrift = std::abs(x);
        }
        float x = -.6f*direction, z = -.8f*direction;
        stride.Straighten(x,z,0,1);
        assert(x == -direction && !z);
    }
    ApproachContact probe;
    for (int i=0; i<12; ++i)
    {
        assert(!probe.Ready(false,true));
        assert(!probe.Ready(false,false));
    }
    for (int i=0; i<3; ++i) assert(!probe.Ready(false,true));
    assert(probe.Ready(false,true));
    assert(probe.Ready(true,false));
    assert(!probe.Ready(false,true));
    // Same decision for initial intent and the queued native input.
    for (float sign : {-1.f,1.f})
    {
        StrikeBasis b{8,sign*650,100};
        assert(b.Allows(8,100,true,sign*650,180,false,700));
        assert(!b.Allows(8,100,true,sign*650,181,true,700));
        assert(!b.Allows(8,100,true,sign*701,0,false,700));
        assert(b.Allows(8,100,true,sign*730,0,true,700));
        assert(!b.Allows(8,100,true,-sign*600,0,false,700));
        assert(!b.Allows(8,100,false,sign*600,0,false,700));
        assert(!b.Allows(8,99,true,sign*600,0,false,700));
        assert(!b.Allows(9,100,true,sign*600,0,false,700));
        assert(!StrikeBasis{}.Allows(8,100,true,sign*600,0,false,700));
    }
}

void TestRunEntry()
{
    using namespace tekken_force;
    classic::AdvanceStride pace;
    float along = 0;
    for (unsigned i=1; i<=51; ++i)
    {
        const float delta = pace.Step(i,false);
        assert(pace.Step(i,false) == delta && pace.frame == i);
        along += delta;
        if (i==36 || i==37) assert(along == 1189);
    }
    assert(along == 1655);
    PlayerControls walk;
    walk.LeaveAdvance(false,false,true);
    for (unsigned i=52;i<=53;++i)
    {
        walk.EnterFight(1,0,false,true,17);
        assert(walk.Steering() && !walk.running);
        along += pace.Step(i,false);
        assert(along == (i==52 ? 1687.f : 1714.f));
    }
    walk.EnterFight(1,0,false,true,17);
    assert(!walk.Steering());
    for (bool rb : {false,true})
    {
        walk.LeaveAdvance(rb,true);
        // Releasing RB after the gate preserves forward momentum for
        // either gesture. Replacing the target cannot inherit the run.
        assert(walk.Sample(45,false,0,false)==TargetAction::None);
        walk.EnterFight(1,0,false,true,17);
        assert(walk.Steering() && walk.running);
        walk.EnterFight(1,0,false,true,18);
        assert(!walk.Steering());
        walk.EnterFight(1,0,false,true,17);
        assert(!walk.Steering());
    }
    // Expanded's two Right taps have 6 and 85 pressed samples.
    // Ignore the 6 units of idle pose drift before the second press.
    pace = {};
    along = 0;
    for (unsigned i=1; i<=6; ++i) along += pace.Step(i,false);
    for (unsigned i=12; i<=30; ++i) along += pace.Step(i,true);
    assert(along == 1829);
    Focus f;
    f.selected = {0,1};
    Candidates choices{};
    choices[0] = {1,4685,0,true};
    PlayerControls c;
    c.LeaveAdvance(true,true);
    for (int i=0; i<9; ++i)
    {
        c.EnterFight(1,0,false,f.OpenLane(choices));
        assert(c.running && !c.freeMovement && !f.pinned);
        along += pace.Step(31+i,true);
    }
    assert(std::abs(along-2742.f) < 2.f);
    // Both GO sprint inputs become an ordinary forward run in combat.
    // Letting go of the modifier must not cycle the target at the gate.
    for (bool modifier : {false,true})
    {
        PlayerControls carry;
        carry.SampleAdvance(10,1,false,modifier);
        if (!modifier)
        {
            carry.SampleAdvance(40,0,false);
            carry.SampleAdvance(90,1,false);
        }
        assert(carry.running);
        carry.LeaveAdvance(modifier,carry.running);
        assert(carry.Sample(120,false,0,false) == TargetAction::None);
        carry.EnterFight(1,0,false,true);
        assert(carry.running && !carry.freeMovement);
        carry.EnterFight(0,0,false,true);
        carry.EnterFight(1,0,false,true);
        assert(!carry.running);
    }
    c.EnterFight(1,0,false,true);
    assert(!c.running);
    choices[3] = {2,-2130,10};
    assert(!f.OpenLane(choices));
    choices[3] = {};
    choices[0].along = 2999;
    assert(!f.OpenLane(choices));
    choices[0].along = 4000;
    f.pinned = true;
    assert(!f.OpenLane(choices));
    for (int i=0; i<4; ++i)
    {
        c.LeaveAdvance(false,true);
        c.EnterFight(i==0 ? 0 : 1,i==1,i==2,i!=3);
        c.EnterFight(1,0,false,true);
        assert(!c.running);
    }
    for (int depth : {-1,1})
    {
        c.Sample(10,false,depth,false);
        c.Sample(30,false,0,false);
        c.Sample(50,false,depth,false);
        assert(c.depthMotion == depth);
        c.InterruptStep();
        c.Sample(65,false,depth,false);
        assert(!c.depthMotion);
        c.Sample(90,false,0,false);
    }
}

void TestSecondaryOverlap()
{
    using namespace tekken_force;
    assert(SecondaryAllowance("") == 0 && SecondaryAllowance("1") == 0);
    assert(SecondaryAllowance("strict") == 0 && SecondaryAllowance("10mm") == 10);
    assert(SecondaryAllowance("off") == -1);
    SecondaryTarget history;
    assert(!history.Observe(0,10,1,180,1));
    assert(history.Observe(7,10,2,180,2) == 7);
    assert(history.Observe(0,10,3,180,3) == 7);
    assert(history.Observe(0,10,3,180,3) == 7);
    assert(!history.Observe(0,10,1,180,4)); // frame reset
    history.Observe(7,10,2,180,5);
    assert(!history.Observe(0,11,3,180,6)); // new move
    history.Observe(7,10,2,180,7);
    assert(!history.Observe(0,10,3,170,8)); // interrupted
    history.Observe(7,10,2,180,9);
    assert(!history.Observe(0,10,3,180,11)); // gap in queries
    history.Observe(7,10,2,180,12);
    assert(history.Observe(9,10,3,180,13) == 9); // new selection
    const ProjectedPoint center{0,0};
    // Relative to the nearest hurt edge in each M14.13 capture.
    for (float gap : {2.595f, 5.602f})
        for (float sign : {-1.0f, 1.0f})
        {
            const float miss = ProjectedGap({sign*(330+gap),0}, {sign*700,0},center,330,330);
            assert(std::abs(miss-gap) < .001f);
            assert(miss > SecondaryAllowance("") && miss <= SecondaryAllowance("10mm"));
        }
    assert(ProjectedGap({-3,0},{3,0},center,1,1) == -1);
    assert(ProjectedGap({1,0},{1,0},center,1,1) == 0);
    assert(ProjectedGap({0,4},{4,0},center,1,1) == 2);
    assert(ProjectedGap({4,0},{0,4},center,1,1) == 2);
    assert(ProjectedGap({-4,0},{0,4},center,1,1) == 2);
    assert(std::isinf(ProjectedGap({0,2},{5,2},center,1,1)));
    assert(std::isinf(ProjectedGap({0,0},{0,0},center,0,0)));
    assert(ProjectedGap({11,0},{16,0},center,1,1) == 10);
    assert(ProjectedGap({12,0},{16,0},center,1,1) > 10);
}

int main()
{
    TestSecondaryOverlap();
    TestFocus();
    TestRunEntry();
    {
        PlayerControls c;
        c.SampleAdvance(0,1,false,true);
        assert(c.running);
        c.SampleAdvance(30,1,false);
        assert(!c.running);
        c.SampleAdvance(40,1,false,true);
        assert(c.running);
        c.SampleAdvance(60,1,true,true);
        assert(!c.running);
        c.LeaveAdvance(true);
        assert(!c.running && !c.freeMovement);
        assert(c.Sample(650,true,0,false)==TargetAction::None);
        assert(c.Sample(700,false,0,false)==TargetAction::None);
        c.Sample(720,true,0,false);
        assert(c.Sample(800,false,0,false)==TargetAction::Cycle);
    }
    {
        PlayerControls go;
        go.SampleAdvance(0, 1, false);
        go.SampleAdvance(80, 1, false);
        assert(!go.running);
        go.SampleAdvance(90, 0, false);
        go.SampleAdvance(170, 1, false);
        go.SampleAdvance(900, 1, false);
        assert(go.running);
        go.SampleAdvance(901, 0, false);
        assert(!go.running);
        go.SampleAdvance(1000, 1, false);
        go.SampleAdvance(1100, 0, false);
        go.SampleAdvance(1251, 1, false);
        assert(!go.running);
        go.SampleAdvance(1300, -1, false);
        go.SampleAdvance(1310, 1, false);
        assert(!go.running);
        go.SampleAdvance(1330, 0, true);
        go.SampleAdvance(1350, 1, false);
        assert(!go.running);
    }
    {
        PlayerControls crouch;
        crouch.Sample(0,false,1,false);
        crouch.Sample(167,false,1,false);
        crouch.BeginCrouch();
        crouch.Sample(184,false,1,false);
        assert(crouch.nativeVerticalHold && !crouch.depthMotion);
        crouch.Sample(200,false,0,false);
        crouch.Sample(217,false,1,false);
        assert(!crouch.nativeVerticalHold && !crouch.depthMotion);
    }
    for (int direction : {-1, 1})
    {
        PlayerControls c;
        c.Sample(1000, false, direction, false);
        c.Sample(1060, false, 0, false);
        assert(c.depthMotion == 0); // One tap never moves into depth.
        c.Sample(1150, false, direction, false);
        assert(c.depthMotion == direction);
        c.Sample(1190, false, 0, false);
        assert(c.depthMotion == direction); // A short second tap completes a step.
        c.Sample(1331, false, 0, false);
        assert(c.depthMotion == 0);

        c = {};
        c.Sample(2000, false, direction, false);
        c.Sample(2050, false, 0, false);
        c.Sample(2150, false, direction, false);
        c.Sample(3200, false, direction, false);
        assert(c.depthMotion == direction); // Holding tap two keeps walking.
        assert(!c.nativeVerticalHold);
        c.Sample(3250, false, 0, false);
        assert(c.depthMotion == 0);

        c = {};
        c.Sample(4000, false, direction, false);
        c.Sample(4300, false, direction, false);
        assert(c.depthMotion == 0 && c.nativeVerticalHold);
        c.Sample(4350, false, 0, false);
        c.Sample(4400, false, direction, false);
        assert(c.depthMotion == 0); // A held first press is not tap one.

        c = {};
        c.Sample(5000, false, direction, false);
        c.Sample(5050, false, 0, false);
        c.Sample(5150, false, direction, true);
        assert(c.depthMotion == 0); // Directional attacks don't initiate steps.

        c = {};
        c.Sample(6000, false, direction, false);
        c.Sample(6060, false, 0, false);
        c.Sample(6251, false, direction, false);
        assert(c.depthMotion == 0); // A late second tap starts a new gesture.
        c.Sample(6300, false, 0, false);
        c.Sample(6380, false, -direction, false);
        assert(c.depthMotion == 0); // Up then down is not a double tap.
        c.Sample(6420, false, 0, false);
        c.Sample(6490, false, -direction, false);
        assert(c.depthMotion == -direction);
        c.Sample(6500, false, -direction, true);
        assert(c.depthMotion == 0); // An attack cancels an ongoing step.
    }
    for (int sign : {-1,1})
    {
        PlayerControls step;
        step.Sample(0,false,sign,false);
        step.Sample(55,false,0,false);
        step.Sample(110,false,sign,false);
        step.Sample(170,true,sign,false);
        assert(step.Sample(220,false,sign,false)==TargetAction::Cycle);
        step.Sample(500,false,sign,false);
        assert(step.depthMotion==sign && !step.nativeVerticalHold);
        step.Sample(510,false,0,false);
        assert(!step.depthMotion);
    }
    PlayerControls c;
    c.Sample(1000, true, 0, false);
    assert(c.Sample(1080, false, 0, false) == TargetAction::Cycle);
    assert(!c.freeMovement);
    c.Sample(1200, true, 0, false);
    assert(c.Sample(1500, true, 0, false) == TargetAction::Release);
    assert(c.freeMovement);
    assert(c.Sample(1700, true, 1, false) == TargetAction::None);
    assert(c.depthMotion == 1);
    assert(c.Sample(1700, true, 1, false) == TargetAction::None);
    assert(c.depthMotion == 1); // Multiple readers cannot repeat an RB action.
    assert(c.Sample(1800, false, 1, false) == TargetAction::None);
    assert(c.freeMovement); // Releasing the hold doesn't reacquire a target.
    c.Sample(2000, true, 0, false);
    assert(c.Sample(2080, false, 0, false) == TargetAction::Nearest);
    assert(!c.freeMovement);
    assert(c.Sample(2080, false, 0, false) == TargetAction::None);
    c.Sample(2200, true, 0, false);
    assert(c.Sample(2600, false, 0, false) == TargetAction::Release);
    assert(c.freeMovement); // A low-rate sampler still recognizes a hold.
    std::puts("PASS depth tap/hold gestures and RB target/free transitions");
}
