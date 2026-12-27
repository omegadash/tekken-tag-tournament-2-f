#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../src/runtime/kernel/classic_pressure.h"
#include <cassert>

using namespace tekken_force::classic;

int main()
{
    // 3-20: both soldiers on the same side when the lead regains
    // its turn. Continue around the player instead of backing into it.
    const auto pass = PassBehind(1391,711,1935,-2000,2300);
    assert(pass.active && pass.x == -2521 && pass.z == 439);
    const auto resume = PassBehind(901,648,1643,-1935,2300);
    assert(resume.x == -2031 && resume.Carry(-76,16));
    assert(!resume.Carry(76,-16));
    const auto braking = PassBehind(640,1130,1436,-1878,2300);
    assert(!braking.Carry(0,78) && braking.Carry(-78,0));
    assert(!PassBehind(640,1328,1436,-1878,2300).Carry(0,78));
    const auto mirror = PassBehind(-1391,-711,-1935,2000,2300);
    assert(mirror.active && mirror.x == -pass.x && mirror.z == -pass.z);
    const auto close = PassBehind(1002,94,1325,-1872,2300);
    assert(close.active && close.x == -182 && close.z == 1056);
    const auto wall = PassBehind(900,220,1100,2000,2300);
    assert(wall.active && wall.z == -1370 && wall.x == -80);
    assert(!PassBehind(-300,800,1200,0,2300).active);
    assert(PassBehind(-22,833,1325,-1872,2300,-74).active);
    assert(!PassBehind(-22,833,1325,-1872,2300,74).active);
    assert(!PassBehind(-1130,833,1325,-1872,2300,-74).active);
    assert(!PassBehind(1800,600,100,0,2300).active);
    assert(!PassBehind(2710,0,1200,0,2300).active);
    assert(WalkFraction(1039,30) == .5f);
    assert(!WalkFraction(920,30) && WalkFraction(910,-30) == 1.f);
    assert(WalkFraction(1170,30) == 1.f && WalkFraction(900,0) == 1.f);
    static_assert(GuardStep(353,13,1060,79) == -20.f);
    assert(MissedLine(353,{900,300,848},{880,300,827}));
    assert(!MissedLine(353,{900,300,848},{880,800,367}));
    assert(!MissedLine(300,{1490,1490,0},{1400,1400,0}));
    assert(MissedLine(354,{800,-800,0},{710,-710,0}));
    assert(!MissedLine(355,{800,-800,0},{710,-710,0}));
    static_assert(GuardStep(296,10,1200,68) == 30.f);
    static_assert(GuardLane(1120,2300) == 1180);
    static_assert(GuardLane(1121,2300) == -1180);
    static_assert(GuardStep(3812,12,980,-10) == -56.f);
    static_assert(GuardStep(3812,13,980,-10) == -10.f);
    static_assert(GuardStep(3812,5,1210,-10) == -10.f);
    static_assert(GuardStep(301,15,820,46) == -42.f);
    static_assert(GuardStep(353,14,810,0) == 0.f && GuardStep(300,1,800,46) == 46.f);
    static_assert(GuardStep(301,15,1400,46) == 46.f);
    static_assert(LowApproach(1520,1) == 40 && LowApproach(1520,15) == 40);
    static_assert(!LowApproach(920,10) && !LowApproach(1520,16) && !LowApproach(2000,4));
    SoldierSwing guard{};
    guard.action = 300;
    guard.window = {50,55};
    assert(!GuardedKickLine(guard,1,1459,1458));
    guard.contact = true;
    assert(GuardedKickLine(guard,1,1459,1458));
    assert(!GuardedKickLine(guard,-1,1459,1458));
    assert(!GuardedKickLine(guard,1,1459,900));
    assert(!GuardedKickLine(guard,1,1501,1501));
    guard.window.link = 44;
    assert(!GuardedKickLine(guard,1,1459,1458));
    assert(FlankHandoff(12,true,665,-273,719));
    assert(!FlankHandoff(11,true,665,-273,719));
    assert(!FlankHandoff(100,false,665,-273,719));
    assert(!FlankHandoff(20,true,1201,-273,1232));
    static_assert(PartnerMid(true,3,296,1,true,2));
    static_assert(!PartnerMid(true,3,296,1,false,2) && !PartnerMid(true,1,296,1,true,2));
    static_assert(!PartnerMid(false,3,296,1,true,2) && !PartnerMid(true,3,296,2,true,2));
    static_assert(!PartnerMid(true,3,296,1,true,4) && !PartnerMid(true,3,295,1,true,2));
    static_assert(OpeningWait(1,3,2,false,0,false,3812) == 3);
    static_assert(OpeningWait(1,3,3,false,0,false,3812) == 2);
    static_assert(OpeningWait(3,3,3,true,0,false,3808) == 0);
    static_assert(OpeningWait(3,3,3,true,1,false,3808) == 3);
    static_assert(OpeningWait(3,3,2,true,0,false,3808) == 3);
    static_assert(OpeningWait(3,3,3,true,0,true,3808) == 3);
    {
        CpuClock lead, support;
        const auto& pace = Pace(tekken_force::Difficulty::Normal,3);
        support.Strike(pace,OpeningWait(3,3,3,true,0,false,3808),lead);
        assert(support.delay == 30 && lead.partnerHold == 40 && lead.partnerDelay == 60);
    }
    static_assert(OpeningWait(1,3,0,false,0,true,296) == 0);
    static_assert(OpeningWait(1,3,0,true,0,true,355) == 3);
    static_assert(OpeningWait(1,3,0,true,0,false,355) == 1);
    static_assert(OpeningWait(1,3,2,false,2,false,3812) == 1);
    static_assert(OpeningWait(3,3,0,false,3,false,353) == 1);
    static_assert(OpeningWait(3,3,0,false,3,true,353) == 3);
    static_assert(OpeningWait(3,3,0,true,3,false,353) == 3);
    static_assert(OpeningWait(3,3,2,false,3,false,353) == 3);
    static_assert(OpeningWait(3,3,0,false,2,false,353) == 3);
    static_assert(OpeningWait(3,3,0,false,3,false,295) == 3);
    static_assert(PursueString(3,0,2,0,false,2630) && !PursueString(3,0,1,0,false,2630));
    static_assert(!PursueString(3,0,2,0,true,2630) && !PursueString(3,0,3,8,false,2630));
    static_assert(!PursueString(2,0,2,0,false,2630) && !PursueString(3,2,2,0,false,2630));
    static_assert(!PursueString(3,0,3,0,false,1410) && !PursueString(3,0,3,0,false,3500));
    assert(CrossingTurn(true,2,0,100,-1020,1025));
    assert(!CrossingTurn(true,2,1,100,-1020,1025) && !CrossingTurn(true,2,0,0,-1020,1020));
    assert(!CrossingTurn(true,1,0,100,-1020,1025) && !CrossingTurn(false,3,0,100,-1020,1025));
    assert(CrossingPartner(340,700,353) && CrossingPartner(680,-420,296));
    assert(!CrossingPartner(1200,300,296) && !CrossingPartner(600,-800,295));
    assert(CrossingPartner(-800,100,3812) && !CrossingPartner(-800,100,300));
    static_assert(LowRedirect(false,3,301,3,true,5));
    static_assert(!LowRedirect(false,3,301,2,true,5));
    static_assert(!LowRedirect(false,3,301,3,true,4));
    static_assert(!LowRedirect(false,3,301,3,false,5));
    static_assert(!LowRedirect(true,3,301,3,true,5));
    static_assert(!LowRedirect(false,1,301,3,true,5));
    static_assert(Recovery(296,false).link == 47);
    static_assert(Recovery(296,true).link == 42);
    static_assert(Recovery(353,false).neutral == 48);
    static_assert(Recovery(295,false).neutral == 37);
    static_assert(!Recovery(0,false).link);
    for (auto& clip : soldierClips)
    {
        if (!clip.index) continue;
        auto window = Recovery(clip.action,false);
        if (clip.action == 3812 || clip.action == 3805)
            assert(!window.link && window.neutral == (clip.action == 3812 ? 60u : 49u));
        else
            assert(window.link > clip.last);
        assert(!window.neutral || window.neutral >= window.link);
        for (const auto& attack : crowAttacks)
            if (attack.action == clip.action)
            {
                assert(window.neutral == unsigned(attack.neutral));
                if (window.link && clip.action != 376)
                    assert(window.link >= unsigned(attack.recovery));
            }
    }

    static_assert(Recovery(295,false,0x3090).link == 28 && Recovery(295,true).link == 26);
    static_assert(Recovery(301,false).link == 48 && Recovery(301,true).link == 44);
    static_assert(Recovery(354,true).neutral == 50 && Recovery(356,true).neutral == 49);
    static_assert(Recovery(372,true).neutral == 42 && Recovery(3811,false).neutral == 66);
    static_assert(Recovery(376,false).link == 13 && !Recovery(3805,true).link);
    assert(MissedLine(295,{1408,1408,0},{1460,1460,0}));
    assert(!MissedLine(295,{1367,1367,0},{1520,1520,0}));
    assert(!MissedLine(296,{1574,1574,0},{1263,1263,0}));
    assert(MissedLine(296,{1100,-75,1097},{950,250,916}));
    assert(MissedLine(295,{1584,1584,0},{1141,1141,0},true));
    assert(!MissedLine(295,{1584,1584,0},{1141,1141,0}));
    assert(!MissedLine(295,{1584,1584,0},{1040,1040,0},true));
    static_assert(BreakOff(3812,5,1047,22) > 30 && !BreakOff(3812,5,1047,23));
    static_assert(!BreakOff(3812,4,1047,7) && !BreakOff(3812,5,1600,9));
    static_assert(StrikeTravel(3812,10,false,false,false,0,710) == -45.f);
    static_assert(StrikeTravel(3812,10,false,false,false,2,2010) == 0.f);
    static_assert(SoloBackstep(3812,710,29) == 30.5f && !SoloBackstep(3812,710,30));
    static_assert(!SoloBackstep(3812,1150,10) && !SoloBackstep(301,710,10));
    static_assert(!CanLinkLow(3808,1470) && CanLinkLow(3808,960) && CanLinkLow(296,1470));
    assert(MissedLine(3812,{1593,1590,67},{1547,1540,60}));
    assert(!MissedLine(3812,{1593,1590,67},{1340,1330,60}));
    assert(!MissedLine(3808,{1800,0,1800},{1700,0,1700}));
    assert(ClearLane(517,488,1236,477,488,1500,false)>0);
    assert(ClearLane(517,488,1236,477,1450,1500,false)<0);
    assert(!ClearLane(-517,-488,1236,477,488,1500,false));
    assert(!ClearLane(500,900,1600,0,900,1500,false));
    assert(StrikeTravel(296,32,true,false,true,3) < 0);
    SoldierSwing kick{123,2,240,305,9,Recovery(305,false)};
    assert(kick.Matches(123,2,240,25) && !kick.Matches(123,2,240,13));
    assert(!kick.Matches(124,2,240,25) && !kick.Matches(123,2,220,25));
    assert(kick.Released(43,43,1) && kick.Matches(123,2,240,25));
    assert(!kick.Released(9,9,1));
    kick.action = 3811;
    assert(kick.Matches(123,2,240,25) && !kick.Matches(123,3,240,25));
    SoldierSwing s{100,2,240,296,15,Recovery(296,false)};
    assert(!s.Matches(100,2,240,25));
    assert(s.Matches(100,2,240,1));
    assert(!s.Matches(100,2,230,1) && !s.Matches(101,2,240,1));
    assert(!s.Matches(100,3,240,1) && !s.Matches(100,2,240,12));
    assert(!s.Released(15,15,0) && !s.Released(22,21,5));
    assert(s.Released(28,27,2));
    CpuClock reserve{};
    assert(OutsideGap(3,reserve) == 1130.f);
    reserve.partnerDelay = 21;
    assert(OutsideGap(3,reserve) == 1500.f && OutsideGap(2,reserve) == 1130.f);
    reserve.partnerDelay = 20;
    reserve.delay = 19;
    assert(OutsideGap(3,reserve) == 1500.f);
    reserve.delay = 18;
    assert(OutsideGap(3,reserve) == 1130.f);
    CpuClock clock{};
    clock.partnerDelay = 15;
    assert(PrepareFlank(clock,true) && !PrepareFlank(clock,false));
    static_assert(CoverSweep(3,3,1,3808,1));
    static_assert(!CoverSweep(3,3,1,3808,2) && !CoverSweep(3,3,1,295,1));
    static_assert(!CoverSweep(3,2,1,3808,1) && !CoverSweep(2,3,1,3808,1));
    static_assert(RunIntoMid(2,3,0,4,1812,7) && RunIntoMid(2,3,0,4,1345,0));
    static_assert(!RunIntoMid(2,3,0,4,1812,9) && !RunIntoMid(2,3,0,4,1141,0));
    static_assert(!RunIntoMid(2,3,0,4,1857,1) && !RunIntoMid(2,3,1,4,1345,0));
    static_assert(!RunIntoMid(3,3,0,4,1345,1) && !RunIntoMid(2,3,0,3,1345,1));
    {
        SoldierSwing probe{};
        probe.action = 295;
        probe.activeEnd = 12;
        assert(!ProbeRecovery(2,1,false,2,probe,18,false));
        assert(ProbeRecovery(2,1,false,2,probe,19,false));
        assert(!ProbeRecovery(2,1,true,2,probe,19,false));
        assert(!ProbeRecovery(2,1,false,2,probe,19,true));
        probe.contact = true;
        assert(!ProbeRecovery(2,1,false,2,probe,19,false));
    }
    assert(!clock.CanStart(cpuRows[1][3],true,4095));
    clock.partnerHold = 1;
    assert(!PrepareFlank(clock,true));
    SoldierSwing falling{};
    falling.action = 300;
    assert(FallingLink(falling,true,2,true) == 295);
    assert(!FallingLink(falling,false,2,true) && !FallingLink(falling,true,2,false));
    assert(!FallingLink(falling,true,1,true) && !FallingLink(falling,true,4,true));
    falling.action = 305;
    assert(FallingLink(falling,false,1,true) == 300);
    assert(!FallingLink(falling,false,1,false));
    falling.followThrough = true;
    falling.action = 295;
    assert(FallingLink(falling,true,3,false) == 300);
    assert(!FallingLink(falling,true,4,false) && !FallingLink(falling,false,3,false));
    falling.action = 300;
    assert(!FallingLink(falling,true,2,true));
    static_assert(ClosingPartner(3812,true,117,true,96));
    static_assert(!ClosingPartner(3812,false,117,true,96));
    static_assert(!ClosingPartner(3812,true,0,true,96));
    static_assert(!ClosingPartner(3812,true,117,true,38));
    static_assert(!ClosingPartner(296,true,117,true,96));
    assert(CloseFlank(870,-480,994) && !CloseFlank(200,-660,690));
    assert(RecoilLine(1,834,987,945));
    assert(!RecoilLine(-1,834,987,945) && !RecoilLine(1,834,987,600));
    assert(!RecoilLine(1,950,1090,1070) && !RecoilLine(1,300,1300,1300));
    assert(CloseFlank(782,836,1145) && !CloseFlank(300,980,1025));
    assert(CloseFlank(850,740,1127) && !CloseFlank(1450,180,1461));
    assert(!CanPassTurn(true,3,5,s) && !CanPassTurn(false,5,5,s));
    assert(CanPassTurn(true,5,5,s));
    s.evaluated = true;
    assert(CanPassTurn(true,2,5,s));
    s.link = true;
    assert(!CanPassTurn(true,2,5,s));
    assert(!s.Released(22,4,0) && s.Released(47,46,0));
    assert(s.HoldsClock(43,false) && !s.HoldsClock(28,true));
    s.action=3812;
    s.window=Recovery(3812,false);
    s.evaluated=s.link=false;
    assert(CanPassTurn(true,1,5,s));
    assert(s.HoldsClock(35,false) && !s.HoldsClock(36,false));

    static_assert(LongProbe(3,0,2,0) && LongProbe(3,0,3,0));
    static_assert(!LongProbe(3,0,2,1) && !LongProbe(3,3,3,0) && !LongProbe(2,0,3,0));
    assert(LongLine(2029,471,2083,1900) && !LongLine(2029,471,2083,-100));
    assert(!LongLine(2227,497,2282,2000));
    assert(LongLine(1854,915,2067,1900) && !LongLine(1400,1200,1844,1800));
    assert(PressureLine(1537,-758,1714,690));
    assert(!PressureLine(1537,-900,1780,690));
    assert(!PressureLine(-1537,-758,1714,690));
    assert(!PressureLine(1840,500,1907,690));
    assert(!PressureLine(55,260,266,690));
    static_assert(!LeadSpacing(2,2,100) && !LeadSpacing(3,1,100));
    static_assert(!LeadSpacing(3,2,18) && LeadSpacing(3,2,19) == 1650.f);
    static_assert(!LeadSpacing(3,3,100));
    {
        CpuClock waiting;
        waiting.delay = 43;
        assert(ReserveSpacing(2,1,false,2,1,false,waiting) == 1490.f);
        assert(!ReserveSpacing(2,1,false,2,1,true,waiting));
        assert(!ReserveSpacing(2,1,false,3,1,false,waiting));
        assert(!ReserveSpacing(2,1,false,2,2,false,waiting));
        assert(!ReserveSpacing(2,3,true,0,2,false,waiting));
        assert(ReserveSpacing(2,3,true,0,4,false,waiting) == 2460.f);
        assert(!ReserveSpacing(2,1,true,0,4,false,waiting));
        assert(!ReserveSpacing(3,2,true,0,1,false,waiting));
        assert(!ReserveSpacing(3,3,true,1,1,false,waiting));
        assert(!ReserveSpacing(3,3,false,3,1,true,waiting));
        assert(ReserveSpacing(3,2,true,4,2,false,waiting) == 1650.f);
        assert(ReserveSpacing(2,3,false,4,1,false,waiting) == 1800.f);
        waiting.delay = 14;
        assert(!ReserveSpacing(2,3,true,0,4,true,waiting));
        assert(!ReserveSpacing(3,3,true,1,2,false,waiting));
        waiting.partnerDelay = 30;
        assert(ReserveSpacing(3,3,true,1,2,false,waiting) == 1650.f);
    }
    static_assert(CarryWithdrawal(1650,909,-32000));
    static_assert(!CarryWithdrawal(1650,909,0) && !CarryWithdrawal(1650,909,32000));
    static_assert(!CarryWithdrawal(1650,1650,-32000) && !CarryWithdrawal(0,909,-32000));
    float travel = 0;
    for (unsigned age=1; age<=36; ++age)
    {
        travel += StrikeTravel(3812,age,false,false,false);
        if (age == 12) assert(travel == 0);
        if (age == 18) assert(travel == -120);
        if (age == 30) assert(travel == -600);
    }
    assert(travel == -800);
    assert(!StrikeTravel(296,3,false,false,false));
    assert(StrikeTravel(296,3,false,true,false) == 68);
    assert(StrikeTravel(296,19,true,false,false) == 43);
    assert(!StrikeTravel(296,19,false,true,false));
    assert(!ReloadAttack(ChainInput(295,353,1),true));
    assert(ReloadAttack(ChainInput(295,353,1),false));
    assert(!ReloadAttack(ChainInput(353,295,6),true));
    assert(ReloadAttack(ChainInput(296,295,2),true));
}
