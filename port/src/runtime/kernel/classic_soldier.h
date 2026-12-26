#pragma once
#include "classic_ai.h"
#include "classic_scripts.h"
#include <string_view>

namespace tekken_force::classic {

// Both PS1 slots use Crow's move key 20. Slot two can choose a low
// kick or uppercut independently of the lead soldier. The staged
// Fortress pairs at 8192 and 16384 both opened with the long kick.
constexpr int SoldierMove(float range, unsigned draw, unsigned chapter, int rank,
                          bool second, bool opening, bool dash = false,
                          unsigned chain = 1, int previous = 0)
{
    if (opening && !second)
    {
        if (chapter == 3 && rank >= 2) return 3812;
        if (chapter == 2 && rank == 3) return 296;
        return CrowMove(range, draw, chapter, true);
    }
    if (opening)
    {
        constexpr int first[] = {3812, 300, 295, 296};
        if (chapter == 2 && rank == 3) return 296;
        if (chapter == 3 && rank == 3) return 3808;
        return chapter == 3 && rank >= 2 ? 295 : first[std::min(chapter,3u)];
    }
    // All sampled 305 starts came out of a run (action 27), including
    // several inside jab range. A distant standing actor cannot use it.
    const auto pick = draw & 7;
    if (dash && chain <= 1 && previous != 305)
        return chapter >= 2 && range > 960.f && pick < 2 ? 3811 : 305;
    // Recoil can separate an already committed pair beyond standing range.
    // Select links at the original engagement range, including fallback moves.
    if (range > 1100.f && chain <= 1)
    {
        // The first Darkness kick can be followed by a jab at the
        // edge of reach. A standing probe can miss a recovering target.
        if (pick & 1) return 3812;
        return second || (pick & 2) ? 295 : 296;
    }

    // Approximate the observed next strikes within 45 neutral ticks of
    // the same Crow's previous attack. Ignore single-frame input redirects
    // and the running kick's continuation. Both slots consume one move draw.
    if (second && rank >= 2 && previous == 295 && pick < 2) return 372;
    // Backstreets favors single mids. The later Darkness lead can
    // repeat a right kick before switching to the crouching poke.
    if (!second && !chapter && !rank && pick < 4) return 296;
    if (!second && rank >= 2 && chain > 1)
    {
        if (previous == 296 && pick < 4) return 301;
        if (previous == 301) return (pick & 1) ? 353 : 301;
    }
    if (!second && chapter)
    {
        constexpr int afterRight[] = {353,300,295,3812,301,3812,295,295};
        constexpr int afterJab[]   = {300,353,353,296,3812,353,295,300};
        constexpr int afterMid[]   = {353,295,296,356,3812,296,295,355};
        constexpr int afterKick[]  = {3812,354,295,3812,296,3812,295,3812};
        switch (previous)
        {
            case 296: return afterRight[pick];
            case 295: return afterJab[pick];
            case 353: return chapter == 2 && pick == 7 ? 372 : afterMid[pick];
            case 300: return afterKick[pick];
            case 305: return (pick & 1) ? 300 : 353;
            case 3811: return (pick & 1) ? 295 : 296;
        }
    }
    if (!second)
    {
        if (rank && range < 1000.f && pick == 5) return 354;
        return CrowMove(std::min(range, 1100.f), draw, chapter);
    }
    if (previous == 296 && pick < 2) return 300;
    constexpr int secondMoves[] = {295, 296, 300, 301, 354, 355, 295, 3812};
    return secondMoves[pick];
}

constexpr unsigned SoldierCommand(int action)
{
    if (action == 354) return 0x800au; // d/f+2
    if (action == 355) return 0x1002u; // d+3
    if (action == 356) return 0x2002u; // d+4
    if (action == 372) return 0x400au; // d/f+1
    if (action == 3808) return 0x1006u; // d/b+3
    if (action == 3811) return 0x3008u; // f+3+4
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
