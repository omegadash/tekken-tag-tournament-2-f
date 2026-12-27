#pragma once
#include "classic_ai.h"
#include "classic_scripts.h"
#include <cmath>
#include <string_view>

namespace tekken_force::classic {

// The lead's blocked left kick in Darkness 2-18 and Fortress 3-18
// branched at +50, six ticks later than a hit or a miss. Keep the
// ordinary return to neutral, link decision and partner timing.
constexpr unsigned SoldierGuardLink(int action, bool second, unsigned link, unsigned neutral)
{
    return action == 300 && !second && link == 44 && neutral >= 50 ? 50 : link;
}

// 3812 connected at about 800 units in 3-21. The retreating leg
// passed outside at 1308..1429 in 2-21 and 1-1. Both the actor and
// the published pose must be clear before rejecting the native query.
constexpr bool ShortRetreat(int action, float root, float swept)
{
    return action == 3812 && root > 1180.f && swept > 1180.f;
}

// In 3-1 the player was already upright across the support's attack
// line when the second kick ended. Allow the retreat on this side only
// after the missed string finishes, with the same turn and target.
constexpr bool RetreatAcross(int chapter, int rank, bool support, bool missedString,
                             int action, unsigned chain, float side, float depth, float range)
{
    return chapter == 3 && !rank && support && missedString && action == 300 && chain == 4 &&
        side < 0 && depth >= -720.f && depth <= 720.f && range > 920.f && range <= 1730.f;
}

// A clean high-rank support entry in 2-21 can repeat the mid, then
// retreat after a block. It still needs the chain, lane and clock gates.
constexpr bool PairedMid(unsigned chapter, int rank, bool second, int action,
                          unsigned chain, bool hit, bool blocked)
{
    return chapter == 2 && rank == 3 && second && action == 296 &&
        ((chain == 1 && hit) || (chain == 2 && blocked));
}

// Context that survives the previous motion's return to idle.
// Only use these options after the controller has won its normal turn.
struct SoldierOpening
{
    bool afterLaunch = false;
    bool coveringLow = false;
    bool afterSweep = false;
};

// Both PS1 slots use Crow's move key 20. Slot two can choose a low
// kick or uppercut independently of the lead soldier. The staged
// Fortress pairs at 8192 and 16384 both opened with the long kick.
constexpr int SoldierMove(float range, unsigned draw, unsigned chapter, int rank,
                          bool second, bool opening, bool dash = false,
                          unsigned chain = 1, int previous = 0,
                          bool rising = false, bool stationary = false, bool guarded = false,
                          SoldierOpening context = {})
{
    if (opening && !second)
    {
        if (chapter == 3 && rank >= 2) return 3812;
        if (chapter == 2 && rank == 1 && stationary) return 353;
        if (chapter == 2 && rank == 3) return 296;
        return CrowMove(range, draw, chapter, true);
    }
    if (opening)
    {
        constexpr int first[] = {3812, 300, 295, 296};
        if (chapter == 2 && rank == 3) return 296;
        if (chapter == 3 && rank == 3) return 3808;
        if (chapter == 3 && !rank && stationary) return 355;
        return chapter == 3 && rank >= 2 ? 295 : first[std::min(chapter,3u)];
    }
    // All sampled 305 starts came out of a run (action 27), including
    // several inside jab range. A distant standing actor cannot use it.
    const auto pick = draw & 7;
    // Rising and crouching variants have their own recovery and reach.
    // The second right kick is only available through the first kick.
    if (previous == 376 && chain > 1) return 3805;
    // Darkness 2-1: use the jab to test the distance after the opening
    // launch. It can fall short and hand the next entry to the partner.
    if (!second && chain == 1 && !rising && !stationary && context.afterLaunch &&
        chapter == 2 && rank == 1 && range >= 960.f && range <= 1640.f && pick < 5) return 295;
    // Fortress 3-1: the second Crow breaks off with a retreating kick
    // after the long mid, kick, jab, kick string. Do not redirect a
    // counter, guard or short low string into a free launcher.
    if (second && chapter == 3 && !rank && chain >= 5 && previous == 300 &&
        !guarded && !stationary && range > 920.f) return 3812;
    // Fortress 3-18: the lead covers the low entry with a standing
    // probe, rather than jumping straight through its partner.
    if (!second && chapter == 3 && !rank && stationary && context.coveringLow &&
        chain == 1 && range <= 1640.f && !rising) return 296;
    if (!second && chapter == 3 && !rank && stationary && guarded && chain > 1)
    {
        if (previous == 296 && chain == 2 && pick >= 4) return 353;
        if (previous == 353 && chain == 3) return 3812;
    }
    // After the rank-three partner's long sweep the lead can probe
    // with a quick jab. Reserve a running kick for a genuine run.
    if (!second && chapter == 3 && rank == 3 && context.afterSweep &&
        chain == 1 && !stationary && range <= 1320.f && !dash && !rising) return 295;
    // A landed jab in 3-21 branches to the crouch punch, including
    // the long entry after the support's sweep. Do not change a block.
    if (!second && chapter == 3 && rank == 3 && previous == 295 && !guarded &&
        !stationary && !rising && chain == 2 && range <= 1700.f) return 353;
    if (second && chapter == 2 && rank == 3 && previous == 296 && !stationary)
    {
        if (chain == 2 && !guarded) return 296;
        if (chain == 3 && guarded) return 3812;
    }
    // The first Darkness soldier probes an upright guard twice
    // before the mid. Each link still needs its own block and roll.
    if (stationary && guarded && !second && chapter == 2 && rank == 1 && previous == 353 && chain > 1)
        return chain == 2 ? 353 : 296;
    // Both stationary probes branch to a standing jab from a
    // guarded lead kick. The recovery and continuation gates must
    // still admit the new link before choosing that jab.
    if (stationary && guarded && !second && chapter >= 2 && previous == 300 && chain > 1)
        return 295;
    // The idle Fortress defender blocks the first mid. The lead then
    // gives ground with a long kick instead of driving into a jab.
    if (stationary && guarded && previous == 296 && chain > 1 && pick < 4) return 3812;
    if (range <= 1350.f && chain <= 1)
    {
        if (rising || previous == 355 || previous == 356)
        {
            constexpr int rise[] = {372,373,375,376,372,376,295,296};
            return rise[pick];
        }
        // Reserve the sweep for low strings. An idle guard in the
        // reference usually sees mids and a long kick, rarely a sweep.
        if (stationary && previous == 353 && pick <= 1) return 364;
    }
    if (dash && chain <= 1 && previous != 305)
        return chapter >= 2 && range > 960.f && pick < 2 ? 3811 : 305;
    // The Backstreets lead alternated single mids and retreating kicks
    // at similar distances. A short approach need not end with a jab.
    if (!second && !chapter && !rank && chain <= 1)
    {
        constexpr int singles[] = {296,296,296,3812,301,295,3812,3812};
        return singles[pick];
    }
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
    // The partner can follow the mid-kick pair with a jab then a
    // second kick. Retain alternatives and respect the string limit.
    if (second && chain > 1 && previous == 300 && pick < 4) return 295;
    if (second && chain > 2 && previous == 295 && pick >= 2 && pick < 6) return 300;
    if (second && rank >= 2 && previous == 295 && pick < 2) return 372;
    // A later Darkness lead can repeat a right kick before a crouching poke.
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
    if (previous == 296 && chain > 1)
    {
        if (rank >= 2 && pick < 4) return chain < 3 ? 296 : 3812;
        if (pick < 4) return 300;
    }
    if (previous == 372 && chain > 1 && pick < 5) return 300;
    constexpr int secondMoves[] = {295, 296, 300, 301, 354, 355, 295, 3812};
    // The Fortress partner opens low against a standing defender,
    // then returns to a standing kick on the next close entry.
    if (stationary && chapter == 3 && !rank && chain <= 1 && secondMoves[pick] == 355)
        return 301;
    return secondMoves[pick];
}

constexpr unsigned SoldierCommand(int action)
{
    if (action == 354) return 0x800au; // d/f+2
    if (action == 355) return 0x1002u; // d+3
    if (action == 356) return 0x2002u; // d+4
    if (action == 364) return 0x1006u; // d/b+3
    if (action == 372) return 0x400au; // d/f+1
    if (action == 373) return 0x800au;
    if (action == 375) return 0x1000u;
    if (action == 376 || action == 3805) return 0x2000u;
    if (action == 3808) return 0x1006u; // d/b+3
    if (action == 3811) return 0x3008u; // f+3+4
    return NativeCommand(action);
}

inline constexpr unsigned retreatFirst = 1448, retreatLast = 1450;

constexpr bool RetreatClip(unsigned move, unsigned table)
{
    return table && move >= table && (move - table) % 112 == 0 &&
           (move - table) / 112 >= retreatFirst && (move - table) / 112 <= retreatLast;
}

// Both vectors use the camera's floor axes. A sideways correction should
// neither start a retreat nor restart its first frame on a shallow turn.
inline bool RetreatStep(float along, float depth, float toAlong, float toDepth, bool backing)
{
    const float step = std::hypot(along,depth), range = std::hypot(toAlong,toDepth);
    if (step < 1.f || range < 1.f) return false;
    const float direction = (along*toAlong + depth*toDepth) / (step*range);
    return direction < (backing ? -.15f : -.55f);
}

// The walk selector can resolve an index against the active table.
// Check both references before asking it to switch gait.
template<class Word, class Half, class Name>
bool RetreatBank(unsigned actor, Word word, Half half, Name name)
{
    const auto id = word(actor + 88);
    const auto bank = word(actor + 136), active = word(actor + 272);
    if ((id != 98 && id != 99) || !bank || !active || half(bank + 138) != 1438) return false;
    const auto moves = word(bank + 416);
    if (!moves || word(bank + 420) != 3577 || word(active + 420) <= retreatLast ||
        word(active + 416) != moves) return false;
    constexpr std::string_view labels[] = {"sWALK_00B", "sWALK_00BMv", "sWALK_00BLp"};
    for (unsigned i = retreatFirst; i <= retreatLast; ++i)
    {
        const auto entry = moves + i * 112;
        // The raw walk records have zero duration until relocation.
        if (!word(entry + 8) || word(entry + 60) > 0xffff || word(entry + 100) || word(entry + 104) ||
            std::string_view(name(entry)) != labels[i - retreatFirst]) return false;
    }
    return true;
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
