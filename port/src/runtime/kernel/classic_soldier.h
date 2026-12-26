#pragma once
#include "classic_ai.h"
#include "classic_scripts.h"
#include <string_view>

namespace tekken_force::classic {

// Both PS1 slots use Crow's move key 20. Slot two can choose a low
// kick or uppercut independently of the lead soldier. The staged
// Fortress pairs at 8192 and 16384 both opened with the long kick.
constexpr int SoldierMove(float range, unsigned draw, unsigned chapter, int rank,
                          bool second, bool opening)
{
    if (!second)
    {
        if (opening && chapter == 3 && rank >= 2) return 3812;
        if (opening && chapter == 2 && rank == 3) return 296;
        if (!opening && rank && range < 1000.f && (draw & 7) == 5) return 354;
        return CrowMove(range, draw, chapter, opening);
    }
    if (opening)
    {
        constexpr int first[] = {3812, 300, 295, 296};
        if (chapter == 2 && rank == 3) return 296;
        if (chapter == 3 && rank == 3) return 3808;
        return chapter == 3 && rank >= 2 ? 295 : first[std::min(chapter,3u)];
    }
    if (range > 1100.f) return (draw & 1) ? 3812 : 295;
    constexpr int secondMoves[] = {295, 296, 300, 301, 354, 355, 295, 3812};
    return secondMoves[draw & 7];
}

constexpr unsigned SoldierCommand(int action)
{
    if (action == 354) return 0x800au; // d/f+2
    if (action == 355) return 0x1002u; // d+3
    if (action == 3808) return 0x1006u; // d/b+3
    return NativeCommand(action);
}

// Validate each actor's own relocated table. TU3 82313D38 resolves
// animations and hit rows in place. 82314EA0 can switch to the opponent
// for an index past the active table, so check both counts first.
template<class Word, class Half, class Name>
unsigned SoldierEntry(unsigned actor, int action, Word word, Half half, Name name)
{
    const auto id = word(actor + 88);
    const auto bank = word(actor + 136), active = word(actor + 272);
    if ((id != 98 && id != 99) || !bank || !active || half(bank + 138) != 1438) return 0;
    const auto moves = word(bank + 416), count = word(bank + 420);
    if (!moves || count != 3577) return 0;
    for (const auto& clip : soldierClips)
    {
        if (!clip.index || clip.action != action) continue;
        if (clip.index >= count || clip.index >= word(active + 420)) return 0;
        const auto entry = moves + clip.index * 112;
        const auto hits = word(bank + 336), hit = word(entry + 56);
        // 8229AB50 returns -1 if the animation header is unsupported.
        const auto frames = word(entry + 60);
        if (!hits || clip.hit >= word(bank + 340) || hit != hits + clip.hit * 12 ||
            !word(entry + 8) || frames < clip.last || frames > 0xffff ||
            half(entry + 18) != clip.level || word(entry + 100) != clip.first ||
            word(entry + 104) != clip.last || word(hit + 4) != clip.power ||
            std::string_view(name(entry)) != clip.name) return 0;
        return clip.index;
    }
    return 0;
}

} // namespace tekken_force::classic
