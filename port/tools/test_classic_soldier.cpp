#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../src/runtime/kernel/classic_soldier.h"
#include "../src/runtime/kernel/classic_damage.h"
#include <cassert>
#include <map>

using namespace tekken_force::classic;

static void TestRetreat()
{
    assert(RetreatStep(-35,0,1000,0,false));
    assert(RetreatStep(35,0,-1000,0,false));
    assert(RetreatStep(8,-6,-800,600,false));
    assert(!RetreatStep(0,20,0,1000,true));
    assert(!RetreatStep(-20,0,0,1000,true));
    assert(!RetreatStep(0,0,1000,0,true));
    assert(!RetreatStep(20,10,0,0,true));
    assert(!RetreatStep(-4,10,1000,0,false));
    assert(RetreatStep(-4,10,1000,0,true));
    assert(!RetreatStep(-1,10,1000,0,true));

    constexpr unsigned actor = 1024, bank = 4096, active = 6144, moves = 8192;
    constexpr unsigned start = moves + 1448 * 112;
    static_assert(RetreatClip(start,moves) && RetreatClip(start+112,moves) && RetreatClip(start+224,moves));
    static_assert(!RetreatClip(start+1,moves) && !RetreatClip(start-112,moves));
    static_assert(!RetreatClip(start+336,moves) && !RetreatClip(start,0));
    std::map<unsigned,unsigned> data{
        {actor+88,98}, {actor+136,bank}, {actor+272,active},
        {bank+138,1438}, {bank+416,moves}, {bank+420,3577},
        {active+416,moves}, {active+420,1451}};
    std::map<unsigned,const char*> names{
        {start,"sWALK_00B"}, {start+112,"sWALK_00BMv"}, {start+224,"sWALK_00BLp"}};
    const auto load = [&](unsigned at) { return data.at(at); };
    const auto valid = [&] {
        return RetreatBank(actor,load,load,[&](unsigned row) { return names.at(row); });
    };
    for (const auto& [row, name] : names)
    {
        data[row+8] = 123;
        data[row+60] = data[row+100] = data[row+104] = 0;
    }
    assert(valid());
    data[actor+88] = 99;
    data[start+60] = 35;
    assert(valid());
    for (auto& [row, name] : names)
    {
        auto saved = name;
        name = "sWALK_00F";
        assert(!valid());
        name = saved;
        for (unsigned offset : {8,60,100,104})
        {
            const auto old = data[row+offset];
            data[row+offset] = offset == 8 ? 0 : 0xffffffffu;
            assert(!valid());
            data[row+offset] = old;
        }
    }
    for (unsigned at : {actor+88,actor+136,actor+272,bank+138,bank+416,bank+420,active+416,active+420})
    {
        const auto old = data.at(at);
        data[at] = at == active+420 ? 1450 : 0;
        assert(!valid());
        data[at] = old;
    }
}

int main()
{
    TestRetreat();
    static_assert(SoldierGuardLink(300,false,44,55) == 50);
    static_assert(SoldierGuardLink(300,true,44,55) == 44);
    static_assert(SoldierGuardLink(300,false,0,55) == 0);
    static_assert(SoldierGuardLink(300,false,44,48) == 44);
    static_assert(SoldierGuardLink(301,false,44,54) == 44);
    static_assert(SoldierMove(1200,0,2,1,false,true,false,1,0,false,true) == 353);
    static_assert(SoldierMove(1200,0,2,0,false,true) == 300);
    static_assert(SoldierMove(1459,0,2,1,false,false,false,2,300,false,true,true) == 295);
    static_assert(SoldierMove(1060,0,3,0,false,false,false,2,300,false,true,true) == 295);
    static_assert(SoldierMove(1060,0,3,0,false,false,false,2,300,false,true,false) == 3812);
    static_assert(SoldierMove(1060,0,3,0,false,false,false,2,300,false,false,true) == 3812);
    static_assert(SoldierMove(1050,2,2,1,false,false,false,2,353,false,true,true) == 353);
    static_assert(SoldierMove(1050,2,2,1,false,false,false,3,353,false,true,true) == 296);
    static_assert(SoldierMove(1200,0,1,0,false,true) == 353);
    static_assert(SoldierMove(1200,0,1,0,true,true) == 300);
    static_assert(SoldierMove(1200,0,3,2,false,true) == 3812);
    static_assert(SoldierMove(1200,0,2,3,true,true) == 296);
    static_assert(SoldierMove(1200,0,3,3,true,true) == 3808);
    static_assert(SoldierMove(950,1,3,0,true,true,false,1,0,false,true) == 355);
    static_assert(SoldierMove(950,5,3,0,true,false,false,1,0,false,true) == 301);
    static_assert(SoldierMove(950,5,3,0,true,false,false,1,0,false,false) == 355);
    static_assert(SoldierMove(950,5,2,0,true,false,false,1,0,false,true) == 355);
    static_assert(SoldierPower(3808,10) == 10 && SoldierCommand(3808) == 0x1006u);
    static_assert(SoldierPower(354, 20) == 20 && SoldierPower(355,13) == 12);
    static_assert(SoldierPower(356, 11) == 10 && SoldierCommand(356) == 0x2002u);
    static_assert(SoldierPower(372, 12) == 12 && SoldierCommand(372) == 0x400au);
    static_assert(SoldierPower(3811, 20) == 20 && SoldierCommand(3811) == 0x3008u);
    static_assert(SoldierMove(700,4,2,1,false,false,true,1) == 305);
    static_assert(SoldierMove(1200,0,3,1,false,false,true,1) == 3811);
    static_assert(SoldierMove(1200,2,2,0,false,false) == 295);
    static_assert(SoldierMove(900,1,3,2,false,false,false,1,355) == 373);
    static_assert(SoldierMove(900,2,3,2,true,false,false,1,0,true) == 375);
    static_assert(SoldierMove(900,3,3,2,true,false,false,1,356) == 376);
    static_assert(SoldierMove(900,5,2,2,true,false,false,2,376) == 3805);
    static_assert(SoldierMove(900,1,3,2,true,false,false,1,353,false,true) == 364);
    static_assert(SoldierMove(900,2,3,0,false,false,false,2,296,false,true,true) == 3812);
    static_assert(SoldierMove(900,2,3,0,false,false,false,2,296,false,true,false) == 295);
    static_assert(SoldierMove(900,2,2,3,true,false,false,2,296) == 296);
    static_assert(SoldierMove(900,2,2,3,true,false,false,3,296) == 3812);
    static_assert(SoldierMove(850,1,3,2,true,false,false,2,295) == 372);
    static_assert(SoldierMove(850,3,3,2,false,false,false,2,353) == 356);
    static_assert(SoldierMove(1700,1,3,0,false,false,false,2,295) == 353);
    static_assert(SoldierMove(1700,2,3,0,false,false,false,2,296) == 295);
    for (unsigned draw = 0; draw < 8; ++draw)
    {
        assert(SoldierMove(1300,draw,2,1,false,false) != 305);
        assert(SoldierMove(1700,draw,0,1,false,false,true,2,301) != 305);
        assert(SoldierMove(850,draw,2,1,false,false,true,2,300) != 305);
        assert(SoldierMove(850,draw,2,1,false,false,true,1,305) != 305);
    }
    const auto pressure = [](unsigned chapter, std::initializer_list<int> expected) {
        CpuRandom random;
        random.Start(chapter);
        int last = 0;
        for (int move : expected)
        {
            last = SoldierMove(850, random.MoveDraw(), chapter, 0, false, !last, false, 1, last);
            assert(last == move);
        }
    };
    pressure(0, {296,296,296,3812,295});
    std::map<int, int> singles;
    for (unsigned draw = 0; draw < 8; ++draw)
        ++singles[SoldierMove(1130,draw,0,0,false,false)];
    assert(singles[296] == 3 && singles[3812] == 3 && singles[301] == 1 && singles[295] == 1);
    pressure(1, {353,296,295});
    static_assert(SoldierMove(1220,2,2,3,false,false,false,2,296) == 301);
    static_assert(SoldierMove(1220,4,2,3,false,false,false,3,301) == 301);
    pressure(2, {300,295});
    pressure(3, {296,295,353,353,295});
    static_assert(SoldierMove(1230,0,3,0,true,false,false,3,300) == 295);
    static_assert(SoldierMove(1230,4,3,0,true,false,false,4,295) == 300);
    for (const auto& clip : soldierClips)
    {
        if (!clip.index) continue; // Optional local TU3 data.
        assert(SoldierPower(clip.action, 0) == 0);
        assert(SoldierPower(clip.action, 1) > 1 && SoldierCommand(clip.action));
        for (const auto& other : soldierClips)
            if (&clip != &other) assert(other.index != clip.index && other.action != clip.action);
        if (clip.action == 305) assert(clip.first == 9 && clip.last == 9);
        constexpr unsigned actor = 1024, bank = 4096, moves = 8192, hits = 500000;
        const auto row = moves + clip.index * 112, hit = hits + clip.hit * 12;
        std::map<unsigned,unsigned> data{
            {actor+88,98}, {actor+136,bank}, {actor+272,bank},
            {bank+138,1438}, {bank+416,moves}, {bank+420,3577},
            {bank+336,hits}, {bank+340,clip.hit+1}, {row+56,hit}, {hit+4,clip.power},
            {row+8,123}, {row+60,80}, {row+18,clip.level},
            {row+100,clip.first}, {row+104,clip.last}};
        const auto load = [&](unsigned at) { return data.at(at); };
        const auto lookup = [&](const char* name) {
            return SoldierEntry(actor,clip.action,load,load,
                [&](unsigned address) { assert(address == row); return name; });
        };
        assert(lookup(clip.name) == clip.index);
        data[actor+88] = 99;
        assert(lookup(clip.name) == clip.index && !lookup("different"));
        data[row+60] = 0xffffffffu;
        assert(!lookup(clip.name));
        data[row+60] = 80;
        for (unsigned address : {actor+88, actor+136, actor+272, bank+138, bank+420,
                                 bank+340, row+8, row+60, row+56, hit+4, row+100, row+104})
        {
            auto saved = data.at(address);
            data.at(address) = 0;
            assert(!lookup(clip.name));
            data.at(address) = saved;
        }
    }
}
