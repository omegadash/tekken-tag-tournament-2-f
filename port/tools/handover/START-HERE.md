# Tekken Force M14.4 · Late waves, boss pressure and camera coverage

## Resume

Use tekken-force-m144-late-pressure based on M14.3 at dab387b. Check branch and Git status first. Read BUILDING.md and port/tools/tekken_force_roadmap.md. M14.4 adds test tooling and evidence only. Keep the M14.3 playable build, all previous builds and profiles intact. Keep concurrent attacks disabled. Include a current documentation ZIP and verify the private recovery archive for every commit. Keep logs, captures, builds, games, saves and private history local. Do not push or merge without authorization.

## Outcome

The Hard replay on an exact copy of M14.3 cleared Tulip against Asuka, lost against Miguel in arena 15 and cleared on Retry Stage with 9,200 points and 80 HP. Loading and transfer checks passed. The strict late pressure check found unresolved events. Keep these visible on future runs.

| Hard encounter | Longest continuous absence in ticks | First strike after walking became available, in ticks |
|---|---:|---|
| Tulip wave 3 | 17 | 87 |
| Tulip wave 4 | 37 | 30, 26 |
| Asuka | 74 | 19, 401 |
| Arena 15 wave 3 | 23 | 42, 36 |
| Arena 15 wave 4 | 0 | 50 |
| Miguel | 0 | Strike 8 ticks early |
| Arena 15 retry, waves 3, 4 and boss | 22, 27, 8 | No confirmed floor sample |

Only posture 12 confirms ground contact. A launch through 14 or 20 can also end without ground contact. Jump posture 25 alone does not count. Timings include evasion and interrupted turns and do not guarantee a minimum response window.

## Open findings

- Miguel issued a strike at tick 23554 while Jun was getting up. The first walkable tick was 23562. No damage followed that attempt. Check a narrow post-knockdown guard through the end of get-up before considering any difficulty change.
- Arena 15 wave four flagged a command at 20071 and damage at 20081. The last launch posture was at 19684. Jun was chaining attacks during the intervening period. A missing walking sample alone cannot establish that she was helpless. Distinguish voluntary attack startup from get-up before gating strikes.
- At 10598, 23482 and 36681 the player lost 40 HP during solo boss fights without a traceable strike in the previous 90 ticks. Both projected torsos were in frame. Trace native move transitions and damage sources before attributing these hits. At the lethal hit at 23921, the zero-life player fails SolidBody. The checker reports the lethal tick and uses the previous living player sample. Captures around the KO show both fighters.

## Extended exposure tests

A private diagnostic copy changed only the initial wave through Stage::Begin after Run::Enter. No change to attack pacing, health, targeting or camera. Never deploy the diagnostic copy. The solo boss trial loaded Normal. The group trial loaded Very Hard.

| Tulip trial | Longest post-entry absence | HP drops | Confirmed walk-to-strike ticks |
|---|---:|---:|---|
| Normal solo boss | 1,736 ticks | 2 | No floor contact |
| Very Hard wave 4 | 1,582 ticks | 11 | 22, 87, 18 |

Both continuous exposure checks passed. During the one HP drop with other enemies outside the frame, slots 0 and 2 were outside and slot 3 issued a visible strike 10 ticks earlier. Across all audited waves, all 98 logged strike and follow-up commands belonged to the active owner. No offscreen attacker was confirmed. Projection cannot establish visual occlusion or exact native contact.

## Repeat

Record a fresh TTT2_TF_GAMEPLAY_TRACE with TTT2_TF_DIAG=1 and TTT2_TF_SELDIAG=1. Confirm the actual level in tf-pace. Use Jun, jump around 750–790 mm as the owner approaches, vary forward input and tap up after landing. For a long separation, hold RB to release lock, use the upper depth lane and hold right for about 21 seconds in wave four. Retreat left from the solo boss. Reacquire and allow pursuit. The checker tracks consecutive ticks for the same live slot and generation after entry. It resets at fight boundaries and reports ambiguous damage for review.

```
python port/tools/test_force_late_pressure.py
python port/tools/check_force_loading.py LOG --difficulty hard --transfer
python port/tools/check_force_late_pressure.py HARD_TRACE --wake
python port/tools/check_force_late_pressure.py GROUP_TRACE --wave 4 --outside 1200 --wake
python port/tools/check_force_late_pressure.py BOSS_TRACE --wave 5 --outside 1200
```

Both host suites and five checker tests passed. The Hard trace returns a failing review status by design until the flagged events are resolved. Repeat with additional characters and Very Hard bosses. Retain M14.3 red KO checks, manual gauge checks and the remaining miss, dodge and multi-target checks.
