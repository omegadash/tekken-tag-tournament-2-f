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
        assert(normal.index == stageIndex[chapter]);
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
