#pragma once
#include "classic_scripts.h"
#include <string_view>

namespace tekken_force::classic {

// The two 304 kicks in Badlands and the opening 641 in Fortress
// struck region 2. TU3 reported regions 8 and 9 on the opening palm.
// Later palms hit several regions. Keep those, counters, blocks and
// airborne hits exactly as reported by the live character.
constexpr unsigned GateRegion(unsigned region, unsigned chapter, unsigned fighter, unsigned attacks,
                              std::string_view move, int raw, unsigned flags)
{
    if ((region != 8 && region != 9) || flags != 0x80400000u || !attacks) return region;
    if (region == 8 && chapter == 1 && fighter == 11 && move == "Km_lk00F" && raw == 30) return 2;
    if (chapter == 3 && fighter == 13 && attacks == 1 && move == "He_Gosyouha" && raw == 25) return 2;
    return region;
}

// These gate starters entered their native animations as soon as
// their CPU waits expired, without another two ticks of anticipation.
constexpr bool GateStarter(unsigned chapter, unsigned fighter, unsigned attacks)
{
    return !attacks && ((chapter == 0 && fighter == 2) || (chapter == 1 && fighter == 11) ||
                        (chapter == 2 && fighter == 9));
}

// Once a close gate duel has started, a native body can prevent
// the last aligning step. Permit a turn after ten blocked attempts.
// Recheck the normal close flank, life, generation and side at input.
constexpr bool GateTurn(unsigned chapter, unsigned attacks, unsigned blocked)
{
    return chapter == 4 || (chapter == 3 && attacks && blocked >= 10);
}

// The first Fortress palm begins at 2045, before the usual close
// approach. Keep the long start exclusive to an aligned, closing pair.
constexpr bool OpeningPalm(unsigned chapter, unsigned fighter, unsigned attacks, float depth, float range)
{
    return chapter == 3 && fighter == 13 && !attacks && depth >= -540.f && depth <= 540.f &&
           range > 1536.f && range <= 2050.f;
}

// Expanded 641 advances 636 units in its twelve startup frames.
// The native He_Gosyouha root stays fixed until impact.
constexpr float PalmStep(unsigned age)
{
    constexpr float steps[] = {2,27,31,34,35,39,43,41,124,112,84,64};
    return age && age <= 12 ? steps[age-1] : 0.f;
}

// Both Underground runs include a crouching probe after a landed
// dive. Preserve the regular draw on a whiff, block or retreat.
constexpr int DoctorPressure(int choice, unsigned previousCommand, bool landed, float range)
{
    if (previousCommand == 0x6008 && landed && range <= 1160.f) return 3650;
    return choice;
}

// A later 3650 can advance too. Keep about one body width free
// once close, and never let the poke track an opponent crossing it.
constexpr float DoctorAdvance(float step, float reach, float side)
{
    if (reach <= 770.f || side < -540.f || side > 540.f) return 0.f;
    return step < reach - 770.f ? step : reach - 770.f;
}

// Original roster order in src/tekken3_t3_roster.h. TTT2 gives Panda and
// Tiger their own slots and substitutes JACK-6 for the older Jack models.
inline constexpr int t3ToTag[] = {
    0, 47, 2, 3, 4, 5, 6, 7, 33, 9, 10, 11, 12, 13, 54, 18, 19, -1, 21, 56, 41
};
struct GuestID { std::string_view key; int fighter; };
inline constexpr GuestID guestIDs[] = {
    {"kazuya", 14}, {"jun", 42}, {"unknown", 44}, {"angel", 50}, {"lee", 15},
    {"bruce", 25}, {"baek", 26}, {"armorking", 30}, {"kunimitsu", 45},
    {"michelle", 51}, {"ganryu", 23}, {"wang", 22}, {"jack2", 19},
    {"pjack", 52}, {"roger", 20}, {"alex", 53}, {"deviljin", 27}, {"panda", 43}
};

constexpr int TagID(std::string_view key)
{
    for (int i = 0; i < 21; ++i)
        if (key == fighterNames[i]) return t3ToTag[i];
    for (const auto& row : guestIDs)
        if (key == row.key) return row.fighter;
    return -1;
}

// The original overlay looks up (fighter * 4 + costume), then the stage.
// Costume -1 follows the player's outfit, reversing it for a mirror match.
constexpr Boss RouteBoss(int fighter, int chapter, int costume = 0)
{
    if (chapter == 4) return {56, 0}; // Underground
    if (chapter < 0 || chapter > 3) return {-1, 0};
    int player = -1;
    for (int i = 0; i < 21; ++i)
        if (fighter >= 0 && t3ToTag[i] == fighter) player = i;
    costume &= 3;
    if (fighter == 1) player = 1; // Marshall shares Forest's route.
    if (fighter == 43) { player = 11; costume = 1; }
    if (fighter == 58) { player = 8; costume = 2; }
    // An alternate Tag outfit on Kuma/Eddy does not change the character.
    if (fighter == 11) costume = 0;
    if (fighter == 33) costume &= 1;
    if (player < 0)
    {
        for (const auto& route : guestRoutes)
        {
            if (fighter < 0 || TagID(route.guest) != fighter) continue;
            const int boss = TagID(route.boss[chapter]);
            if (boss >= 0) return {boss, int((costume != 0) != (fighter == boss))};
            break;
        }
        player = 9; // Expanded uses Jin when a guest or its boss is absent.
    }
    const auto result = bosses[player * 4 + costume][chapter];
    if (result.fighter == 11 && result.costume == 1) return {43, 0};
    if (result.fighter == 8 && result.costume == 2) return {58, 0};
    const int outfit = result.costume < 0 ? int((costume != 0) != (player == result.fighter))
                                         : (result.costume & 1);
    return {t3ToTag[result.fighter], outfit};
}

} // namespace tekken_force::classic
