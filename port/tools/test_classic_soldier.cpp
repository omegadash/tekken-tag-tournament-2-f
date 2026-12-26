#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../src/runtime/kernel/classic_soldier.h"
#include "../src/runtime/kernel/classic_damage.h"
#include <cassert>
#include <map>

using namespace tekken_force::classic;

int main()
{
    static_assert(SoldierMove(1200,0,1,0,false,true) == 353);
    static_assert(SoldierMove(1200,0,1,0,true,true) == 300);
    static_assert(SoldierMove(1200,0,3,2,false,true) == 3812);
    static_assert(SoldierMove(1200,0,2,3,true,true) == 296);
    static_assert(SoldierMove(1200,0,3,3,true,true) == 3808);
    static_assert(SoldierPower(3808,10) == 10 && SoldierCommand(3808) == 0x1006u);
    static_assert(SoldierPower(354, 20) == 20 && SoldierPower(355,13) == 12);
    for (const auto& clip : soldierClips)
    {
        if (!clip.index) continue; // Optional local TU3 data.
        assert(SoldierPower(clip.action, 0) == 0);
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
