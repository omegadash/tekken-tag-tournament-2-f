#include "../src/runtime/kernel/classic_ai.h"
#include <cassert>
#include <cstdio>

using namespace tekken_force;
using namespace tekken_force::classic;

int main()
{
    for (unsigned chapter=0;chapter<5;++chapter)
    {
        const auto& normal = Pace(Difficulty::Normal,chapter);
        constexpr unsigned stageIndex[]{0,3,4,5,5};
        constexpr unsigned limits[]{1,3,4,5,5};
        assert(normal.index == stageIndex[chapter]);
        assert(normal.chainLimit == limits[chapter]);
        assert(!ContinueAttack(normal,0,true,0));
        assert(!ContinueAttack(normal,normal.chainLimit,true,0));
        assert(!ContinueAttack(normal,1,false,normal.chainRoll[1]));
        if (chapter)
            assert(ContinueAttack(normal,1,true,normal.chainRoll[0]-1));
        CpuRandom rng;
        rng.Start(chapter);
        CpuClock lead, reserve;
        lead.Start(normal);
        reserve.Start(normal);
        assert(!lead.strikes);
        lead.Strike(normal,rng.Draw(3),reserve);
        constexpr unsigned refill[]{150,200,100,60,100};
        assert(lead.strikes == 1 && lead.delay == refill[chapter]);
        assert(normal.partnerDelay == (chapter ? 60u : 90u));
        assert(normal.partnerHold == (chapter ? 40u : 60u));
        assert(normal.offTarget == (chapter ? 1024u : 4096u));
        assert(Pace(Difficulty::Easy,chapter).offTarget == 4096);
        assert(&Pace(Difficulty::VeryHard,chapter) == &Pace(Difficulty::Hard,chapter));
    }

    // Backstreets, Normal, hold right. The first CPU starts at 150,
    // reaches the close band after 37 decisions and expires at tick 287.
    const auto& pace = Pace(Difficulty::Normal,0);
    CpuClock first, second;
    first.Start(pace);
    second.Start(pace);
    assert(first.delay==150 && second.delay==150);
    for (unsigned t=204;t<=240;++t) first.Tick(false,t,1600,false,false,false);
    assert(first.delay==113);
    first.Tick(false,241,1499,false,false,false);
    assert(first.delay==111 && first.rate==2);
    for (unsigned t=242;t<=259;++t) first.Tick(false,t,1200,false,false,false);
    for (unsigned t=260;t<=278;++t) first.Tick(false,t,1010,true,false,false);
    for (unsigned t=279;t<=287;++t) first.Tick(false,t,1040,false,false,false);
    assert(first.delay==0 && first.CanStart(pace,true,0));
    assert(!first.CanStart(pace,false,4095));
    const auto& late = Pace(Difficulty::Normal,1);
    assert(!first.CanStart(late,false,1023) && first.CanStart(late,false,1024));

    first.Strike(pace,0,second);
    assert(first.delay==150 && second.partnerDelay==90 && second.partnerHold==60);
    first.Tick(false,301,900,false,true,false);
    assert(first.delay==150 && !first.CanStart(pace,true,0));
    first.Tick(false,302,900,true,false,true);
    assert(first.delay==144);
    first.Tick(false,303,900,true,true,true);
    assert(first.delay==141 && first.rate==3);
    second.Tick(true,687,3900,false,false,false,true);
    assert(second.delay==150 && !second.decision && second.partnerHold==60 && second.partnerDelay==90);
    // No CPU decisions on a held partner. Another strike refreshes
    // the attack lock while leaving an existing input hold alone.
    for (unsigned t=0;t<12;++t) second.Tick(true,t,1400,false,false,false);
    assert(second.delay==150 && second.partnerHold==48);
    first.Strike(pace,3,second);
    assert(first.delay==200 && second.partnerDelay==90 && second.partnerHold==48);
    for (unsigned t=12;t<60;++t) second.Tick(true,t,1400,false,false,false);
    assert(second.delay==150 && second.partnerHold==0);
    second.Tick(true,60,1400,false,false,false);
    second.Tick(true,61,1400,false,false,false);
    assert(second.delay==148 && !second.decision);
    second.delay=0;
    second.Tick(true,62,1400,false,false,false);
    assert(!second.CanStart(pace,true,0));
    for (unsigned t=63;t<=102;++t) second.Tick(true,t,1400,false,false,false);
    assert(second.CanStart(pace,true,0));
    assert(EntrySpeed(22,2500,false) > EntrySpeed(8,2500,false));
    assert(EntrySpeed(22,2500,false) > EntrySpeed(22,1600,false));
    assert(EntrySpeed(37,1800,false) > 0);
    for (unsigned age=38;age<68;++age)
    {
        assert(EntrySpeed(age,1800,false)==0);
        assert(EntrySpeed(age,1535,false)>0);
        assert(EntrySpeed(age,1800,true)>0);
    }
    assert(EntrySpeed(68,1800,false)==80);
    assert(!Pressing(715.f) && Pressing(714.f));
    assert(Anticipation(Difficulty::Normal)==12);
    assert(Anticipation(Difficulty::VeryHard)<Anticipation(Difficulty::Hard));
    assert(Anticipation(Difficulty::Hard)<Anticipation(Difficulty::Normal));
    assert(Anticipation(Difficulty::Normal,3) < Anticipation(Difficulty::Normal,0));
    assert(EntrySpeed(18,1600,true,4) == 30);
    assert(EntrySpeed(54,2450,true,0) == 0 && EntrySpeed(55,2450,true,0) > 0);
    assert(EntrySpeed(38,2400,true,3) > 0);
    assert(EntrySpeed(30,2200,true,1) > 0);
    constexpr int openers[]{296,353,300,296};
    for (unsigned chapter=0;chapter<4;++chapter)
        assert(CrowMove(1150,7,chapter,true) == openers[chapter]);
    assert(BossCommand(2,0,0) == 0x8000 && BossCommand(43,0,0) == 0x1008);
    assert(BossCommand(9,0,0) == 0xc006 && BossCommand(13,0,0) == 0xc000);
    assert(!EntrySpeed(13,4000,true,3) && EntrySpeed(14,4000,true,3) > 0);
    for (unsigned draw=0;draw<8;++draw)
    {
        assert(BossCommand(11,1,draw)==0x4002 && BossCommand(43,1,draw)==0x4002);
        assert(BossCommand(9,2,draw)!=0xc000);
        if (!(draw & 1)) assert(BossCommand(13,1,draw)==0xc000);
    }
    assert(NativeCommand(353)==0x400a);
    assert(CrowMove(950,7)==3812 && NativeCommand(3812)==0x3004);
    assert(CrowMove(1120,7)==305 && NativeCommand(305)==0x2008);
    assert(NativeCommand(DoctorMove(0,7))==0x4006);
    assert(NativeCommand(DoctorMove(1,7))==0x6008);
    assert(NativeCommand(DoctorMove(2,2))==0x1002);
    for (unsigned draw=0; draw<8; ++draw)
        for (unsigned buttons : {BossCommand(9,1,draw),NativeCommand(DoctorMove(4,draw))})
            assert((buttons & 0xf000) && !(buttons & ~0xf00fu));

    CpuRandom a,b;
    a.Start(0);
    b.Start(0);
    unsigned buttons = 0;
    for (unsigned i=0;i<32;++i)
    {
        a.Draw(4095);
        const auto move = CrowMove(900,a.MoveDraw());
        assert(move == CrowMove(900,b.MoveDraw()));
        if (!i) assert(move==296);
        const auto attack = NativeCommand(move);
        assert(attack & 0xf000);
        assert(!(attack & 0x200));
        buttons |= attack & 0xf000;
    }
    assert(buttons==0xf000);
    std::puts("Classic CPU timing and partner gates passed");
}
