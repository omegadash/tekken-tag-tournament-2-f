# Tekken Force M14.5 · Wake-up protection and boss run attacks

## Resume

Use tekken-force-m145-wake based on M14.4 at 45be638. Check branch and Git status first. Read BUILDING.md and port/tools/tekken_force_roadmap.md. Preserve tested builds and profiles. Use separate build folders. Include a documentation ZIP and verify the private recovery archive with every commit. Keep game files, builds, saves, captures, traces and private history local. Do not push or merge without authorization.

## Recovery

The previous posture check ended before the get-up animation finished. Miguel could begin a windup during the transition and issue a command eight ticks before movement returned. WakeProtection now tracks launch and floor postures 12, 14 and 20. A jump alone (25) does not arm protection. New turns are blocked, the current owner cancels its windup and pending follow-up, and native CPU command delivery checks the latch again. The next attack requires a fresh windup. Single ownership, hit detection, life values, damage and difficulty timings are unchanged.

Movement availability releases the latch. A buffered standing attack with one to four native attack shapes also releases it, even when the player skipped neutral. The old arena 15 wave-four trace showed that case at tick 19698. Holding a button alone is insufficient. Stage changes and controller resets clear the latch.

## Source of the 40 HP hits

All three M14.4 events match Co_runspA00. During approach, a native forward run could turn into this attack independently of the Force scheduler. The move put the boss in posture 20, releasing its turn before the hit landed. The old 90-tick command attribution could not identify it.

| Boss | M14.4 ticks | Neutral index | Attack index | Hit frame |
|---|---|---:|---:|---:|
| Asuka | 10598 | 1399 | 272 | 4 |
| Miguel | 23482, 36681 | 1379 | 279 | 5 |

The index is the neutral index plus the signed difference between the hit and neutral move addresses divided by the 112-byte table stride. The private replay logged native move names and table bases. Before the change Miguel reproduced the 40 HP drop twice, at frames 7 and 5. The name-based boss filter returns to native neutral for Co_runspA00, Co_runsp_01, Co_runchop and Co_runrk00. It is limited to the Force boss. The existing Combot filter uses its own indices. The player retains native run attacks.

## Verification

Both host suites and seven trace-checker tests passed. A private harness selected the start wave and boss and logged native moves. It is separate from the playable build. Four patched pressure trials recorded 70 enemy commands and 49 HP drops. All commands respected single ownership. No attack command or windup was recorded during protection, no automatic boss branch reached the live move and no HP drop was 40. The Miguel Hard log recorded two blocked Co_runspA00 transitions.

| Trial | Completed recovery checks |
|---|---|
| Miguel Hard | Run filter exercised. No floor contact. |
| Asuka Hard | Three launch-only returns. Next commands at +43, +44 and +519 ticks. |
| Miguel Very Hard | 88 protected ticks. Next command 15 ticks after walking returned. |
| Wave four Very Hard | Four floor returns. Next commands at +71, +39, +102 and +138 ticks. |

These trials deliberately took hits. Three ended in defeat. Timings include dodges and cancelled attacks and do not guarantee a fixed response window.

A Hard Tulip playthrough on a byte-identical copy of the playable build cleared 13 Combots and Lili with 4,600 points and 61 HP. Loading, late pressure and red KO checks passed. The next commands after the five confirmed floor recoveries took 47, 43, 46, 36 and 36 ticks. One buffered attack bypassed neutral. The log recorded two Co_runspA00 blocks against Lili and no early windup. The six red removals took 7 to 9 ticks. Arena 15 was not replayed end to end in this revision.

## Repeat

Set TTT2_TF_DIAG=1, TTT2_TF_SELDIAG=1 and TTT2_TF_GAMEPLAY_TRACE to a new private file for each attempt. Check tf-pace, tf-turn and tf-run-guard events. Use Jun on Hard or Very Hard. Jump as the owner closes to 750–790 mm, vary forward input and tap up after landing. Test recovery into standing movement and a buffered attack separately. Let the boss chase across the stage to exercise native run transitions. The trace records wakeProtected and autoRunAttack. Run these checks from the repository root with private paths substituted.

```
python port/tools/test_force_late_pressure.py
python port/tools/check_force_late_pressure.py BOSS_TRACE --wave 5 --wake
python port/tools/check_force_late_pressure.py GROUP_TRACE --wave 4 --wake
```

Use --wake only for a completed floor-to-walk-to-command sample. Launch-only and buffered attack returns are separate. Continue manual tests with more characters, wake-up kicks, reversals and throws. Repeat the M14.4 long camera tests and M14.3 red KO checks. Projected torsos cannot establish visual occlusion. Keep concurrent attacks disabled.
