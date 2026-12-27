#pragma once
#include "classic_scripts.h"
#include <string_view>

namespace tekken_force::classic {

// Restrict region translations to the observed native move, power
// and clean standing contact. Preserve blocks, counters and air hits.
constexpr unsigned GateRegion(unsigned region, unsigned chapter, unsigned fighter, unsigned attacks,
                              std::string_view move, int raw, unsigned flags, bool palmReset = false)
{
    if (flags != 0x80400000u || !attacks) return region;
    // Lei's high kick following the floor sequence contacted region 8.
    if (chapter == 0 && fighter == 2 && attacks > 1 && move == "Re_lk00F" && raw == 30 && region == 9)
        return 8;
    if (chapter == 1 && fighter == 11)
    {
        // Two 304 kicks, crouching 366 and the later low 338.
        if (region == 8 && move == "Km_lk00F" && raw == 30) return 2;
        if (region == 12 && move == "Km_t_slpX" && raw == 5) return 9;
        if (region == 0 && move == "Km_t_slk" && raw == 12) return 5;
    }
    // Jin's advancing 357 met region 3, just below the native 4.
    if (chapter == 2 && fighter == 9 && move == "Jz_t_slpF" && raw == 10 && region == 4) return 3;
    if (chapter == 3 && fighter == 13 && move == "He_Gosyouha" && raw == 25)
    {
        // 641 opens against region 2. The palm following the first
        // approach feint and the one after a block both struck 9.
        if (attacks == 1 && (region == 8 || region == 9)) return 2;
        if (palmReset && attacks > 1 && region == 8) return 9;
    }
    // On both observed 3659 contacts the dive struck the torso.
    // A returning TU3 dive sometimes clips the arm instead.
    if (chapter == 4 && fighter == 56 && region == 12 && raw == 25 && move == "Bv_kamikaze")
        return 4;
    return region;
}

// A long native get-up can leave the gameplay roots and the visible
// fighters on opposite bearings. Only trust paired, close poses at
// matching distances. Never turn an attack that is already in flight.
constexpr bool GatePoseFacing(unsigned chapter, unsigned fighter, unsigned command,
                              float range, float visibleRange, float dot)
{
    const bool palm = chapter == 3 && fighter == 13 && command == 0xc000;
    const bool probe = chapter == 4 && fighter == 56 && command == 0x4006;
    return (palm || probe) && dot < 0.f && range >= 420.f && range <= 1160.f &&
           visibleRange >= 420.f && visibleRange <= 1160.f &&
           visibleRange >= range - 90.f && visibleRange <= range + 90.f;
}

// Neutral 1+2 needs the native root bearing at input. Reversing it
// first selects the back-turned attack. Once the palm is selected,
// hold the original pose bearing for its twelve startup frames only.
constexpr bool PalmStartup(unsigned age, std::string_view move)
{
    return age && age <= 12 && move == "He_Gosyouha";
}

// Expanded's post-rise palm followed a guard and struck region 9.
// TU3 can stay wake-protected through that guard. Count the same
// return when a landed palm required a fresh visible bearing.
constexpr bool ResetPalm(unsigned previous, float launchRange, bool landed, bool blocked,
                         bool realigned = false)
{
    return previous == 0xc000 && ((landed && (launchRange > 1536.f || realigned)) || blocked);
}

// TU3 does not share the stance and throw transitions of the gate
// opponents. Reserve their preparation before the native damaging
// move. A turn, interruption or loss of range invalidates the input.
constexpr unsigned GateSetup(unsigned chapter, unsigned fighter, unsigned count,
                             unsigned previous, bool landed, float launchRange, unsigned elapsed = 0)
{
    // Lei rolls to the floor and rises into his low attack (107 ticks).
    if (chapter == 0 && fighter == 2 && count == 1 && previous == 0x8000 && landed) return 107;
    // Jin's 370 -> 352 has a non-damaging catch before 398. The
    // crouching substitute already supplies ten ticks of startup.
    if (chapter == 2 && fighter == 9 && !count) return 34;
    // A clean return from 641 includes a short approach feint.
    // Allow more time to settle after the long-reach opener.
    if (chapter == 3 && fighter == 13 && previous == 0xc000 && landed)
    {
        // Two 45-tick stance windows may have already passed during
        // a long wake. Keep a short turn instead of another full feint.
        if (elapsed >= 2*45) return 6;
        return launchRange > 1536.f ? 37 : 29;
    }
    return 0;
}

// The first successful grab runs through 398 and 394 before the
// next 45-frame stance. A blocked or missed punch has no grab hold.
constexpr bool JinRecovery(unsigned chapter, unsigned fighter, unsigned count,
                           unsigned command, bool landed, unsigned age)
{
    if (chapter != 2 || fighter != 9 || !landed) return false;
    // 398 (88 frames), 394 (25), then the 45-frame stance before 357.
    if (count == 1 && command == 0xc006) return age < 88 + 25 + 45;
    // After 357 the second grab setup again precedes its damaging jab.
    return count == 2 && command == 0x400a && age < 49 + 34;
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
constexpr bool GateFlank(unsigned chapter, unsigned attacks, unsigned fighter)
{
    // Jin and Lei can remain outside the 180-unit approach corridor
    // after their low attacks even when the private wait has elapsed.
    return chapter == 4 || (attacks && (chapter == 3 || (chapter == 2 && fighter == 9) ||
                                        (chapter == 0 && fighter == 2 && attacks >= 2)));
}

constexpr bool GateTurn(unsigned chapter, unsigned attacks, unsigned blocked, unsigned fighter = 0)
{
    return (chapter == 4 || blocked >= 10) && GateFlank(chapter,attacks,fighter);
}

// In Badlands the bear links its short crouching punch into 304 in
// 47 ticks. At native recovery the defender can still be one step
// beyond normal reach. Allow anticipation only. Check range again
// at the actual input, with the usual wake and chain restrictions.
constexpr bool BearLink(unsigned chapter, unsigned fighter, unsigned previous, unsigned chain,
                        bool landed, float range, float depth, float sameSide)
{
    return chapter == 1 && fighter == 11 && previous == 0x4002 && chain == 1 && landed &&
           range > 0.f && range <= 1300.f && depth >= -180.f && depth <= 180.f && sameSide > 0.f;
}

// After 357 the pair can settle just outside the 180-unit corridor.
// Permit a new turn on a shallow angle before the second grab input,
// retaining the normal chain roll, same side and launch checks.
constexpr bool JinLink(unsigned chapter, unsigned fighter, unsigned previous, unsigned attacks,
                       bool landed, float range, float depth, float sameSide)
{
    return chapter == 2 && fighter == 9 && previous == 0x400a && attacks == 2 && landed &&
           range >= 420.f && range <= 820.f && depth >= -240.f && depth <= 240.f && sameSide > 0.f;
}

// Choose a native command after the previous motion, never a timed
// playback. Other matchups and longer approaches use the normal draw.
constexpr unsigned GateCommand(unsigned chapter, unsigned fighter, unsigned count,
                               unsigned previous, float range, unsigned choice)
{
    if (!count || range <= 0.f || range > 1160.f) return choice;
    if (chapter == 0 && fighter == 2)
    {
        // Lei switches from a standing right to the floor, a short
        // low attack and then a high kick. The prone transition lacks
        // a reliable TU3 recovery here. Keep the low kick and high
        // kick in order, without an extra damaging jab for the stance.
        if (previous == 0x8000) return 0x2002;
        if (previous == 0x2002) return 0x1000;
    }
    if (chapter == 1 && fighter == 11)
    {
        if (previous == 0x4002) return 0x1008;
        // After the repeated kick the bear takes the low line.
        if (count > 1 && previous == 0x1008) return 0x1002;
        if (previous == 0x1002) return 0x2002;
    }
    // The Darkness pair of crouching attacks ends in a 13-frame
    // forward low punch. TU3's neutral 1+2 starts a separate string.
    if (chapter == 2 && fighter == 9 && previous == 0xc006)
    {
        if (count == 1) return 0x400a;
        // A point-blank d+1 becomes a heavy standing body punch in
        // TU3. The rear crouching jab keeps the short 398/440 exchange.
        return range <= 820.f ? 0x4006 : 0x4002;
    }
    // Heihachi returns to 641 repeatedly after the movement feints.
    // Replace the short poke at close range. Other draws stay live.
    if (chapter == 3 && fighter == 13 && previous == 0xc000 && choice == 0x400a)
        return 0xc000;
    return choice;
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
// dive. Keep the opening approach and permit another probe at close range.
constexpr int DoctorPressure(int choice, unsigned previousCommand, bool landed, float range,
                             unsigned count = 0)
{
    if (previousCommand == 0x6008 && landed && range <= 1160.f) return 3650;
    // Repeat the first post-dive probe on a clean hit. A native
    // whiff at an angle needs the regular draw to change the line.
    if (landed && count == 3 && previousCommand == 0x4006 && range <= 1160.f) return 3650;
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
