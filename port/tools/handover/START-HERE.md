# Tekken Force M14.6 · Second arena verification

## Resume

Use tekken-force-m146-arena-two based on M14.5 at 4588b65. Check branch and Git status first. Read BUILDING.md and port/tools/tekken_force_roadmap.md. This is a verification milestone. The playable build remains M14.5. Preserve all tested builds and profiles. Keep concurrent attacks disabled. Include an updated documentation ZIP and verify the private recovery archive for every commit. Keep assets, saves, builds, traces, captures and private history local. Do not push or merge without authorization.

## Hard campaign

Jun played from character selection on a byte-identical copy of the M14.5 executable with separate settings and saves. No wave selection, boss override or life override was used. Tulip cleared at 55 HP and 4,600 points. Arena 15 opened with 85 HP, the same fighter, Hard pacing and both opening opponents. The loading and transfer checks passed.

Arena 15 cleared on the first attempt against Devil Jin with 9,200 points and 40 HP. All ten wave checks passed. Both second-arena replacements arrived 42 ticks after the first removal and entered from the opposite side. The rear entry arrived 90 ticks after the opening pair in wave two. There were 13 Combot removals and one solo boss in each arena.

| Arena 15 wave | Score after wave | Enemy commands | HP drops | Protected ticks |
|---|---:|---:|---:|---:|
| 1 | 4,800 | 1 | 1 | 0 |
| 2 | 5,400 | 3 | 1 | 0 |
| 3 | 6,600 | 7 | 6 | 175 |
| 4 | 8,200 | 7 | 6 | 72 |
| Boss | 9,200 | 4 | 2 | 0 |

The next strikes came 49 and 48 ticks after walking returned in wave three. A buffered standing attack ended the wave-four guard without passing through neutral. No strike, windup or damage was observed during the 247 protected ticks. The older M14.3 checker called one windup early because it waited for walking even after Jun had already attacked. The trace shows two attack shapes at release on tick 16036 and the windup starting three ticks later. All 22 second-arena commands respected ownership. No offscreen damage was flagged. The full run had 12 red removals in 7–9 ticks.

Devil Jin delivered two 10 HP hits. No automatic branch was requested during the full run. No 40 HP drop occurred. The boss fight did not produce a floor recovery.

## Targeted boss diagnostic

The separate private diagnostic selected Miguel on Hard in arena 15, started at the boss and supplied three controlled native running starts. Native move selection, ownership, the M14.5 filter and damage processing were unchanged. Co_runspA00 was rejected nine times, including six later attempts without forced starts. Each time Miguel returned to neutral on the next tick, the move never became live and Jun had the same HP twelve ticks later. Ten scheduled commands and two HP drops were recorded. This was a timed test with repeated jumps, not a second campaign clear. It did not establish sustained boss pressure during repeated evasion.

Both host suites in the diagnostic build and all 13 Python tests passed. The updated pressure reports recognize a buffered attack release in M14.5 traces. The older walking-only report had flagged the wave-four windup even though Jun had begun an attack three ticks earlier.

## Repeat

Enable TTT2_TF_DIAG=1, TTT2_TF_SELDIAG=1 and TTT2_TF_GAMEPLAY_TRACE with a new private path. Start a fresh Hard run with Jun. Clear Tulip and continue normally. In the second arena, jump as an enemy approaches about 750–790 mm and vary forward input. Tap up on landing. Allow at least one floor recovery and another strike in waves three through five. Check the boss entering and chasing, red Combot removals, replacements, rewards and final screen.

```
python port/tools/test_force_second_arena.py
python port/tools/test_force_late_pressure.py
python port/tools/check_force_second_arena.py LOG TRACE --difficulty hard --wake
```

The second-arena checker uses the transfer boundary to check the 30 HP bonus up to full life. It isolates retries and checks wave order, gates, spawn timing, scores and the M14.5 guard fields. Only the winning attempt counts for the optional late recovery requirement. Earlier pressure findings remain visible. Only posture 12 qualifies as confirmed floor contact. Jumps alone do not count. The 40 HP list flags amounts to inspect, since a damage amount alone cannot identify the cause.

On a simultaneous hit in Tulip wave two, the last attacker died on the tick Jun lost 9 HP. The game stops projecting defeated actors. The framing checks now use the previous living sample only when it is exactly one tick earlier and belongs to the same generation. The tests cover visible, hidden and replaced attackers. Projection cannot rule out occlusion or prove the source of a hit.

## Remaining checks

Retain the M14.5 targeted Miguel and Asuka tests and M14.4 long retreat tests. Repeat the full route on Very Hard with additional fighters and boss draws. Check wake-up kicks, reversals, throws, a clean miss, depth dodge and eligible multi-target contact before reassessing pressure.
