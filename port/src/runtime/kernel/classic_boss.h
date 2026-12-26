#pragma once
#include "classic_scripts.h"
#include <string_view>

namespace tekken_force::classic {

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
