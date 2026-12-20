# Tekken Force M14.12 · Two-arena overlap comparison

## Resume

Use tekken-force-m1412-campaigns based on M14.11 at a65c862. Check branch and Git status first. Read BUILDING.md and port/tools/tekken_force_roadmap.md. M14.5 remains the playable build. M14.12 adds replay checks and documentation. Leave TTT2_TF_SECONDARY_OVERLAP unset by default. Keep concurrent attacks disabled and preserve all builds and profiles. Include a fresh documentation ZIP and verify the private recovery archive for every commit. Keep builds, captures, logs, saves and assets private. Do not push or merge without authorization.

## Comparison

Both Very Hard campaigns used Jun, Feng Wei in costume two in both arenas, separate profiles and byte-identical copies of the final M14.11 diagnostic executable. The private boss override held the draw constant. The campaigns used normal progression from character select through Tulip and arena 15. The same controller logic reacted to the current fighter positions, so the input ticks and trajectories differed. Compare thresholds on a given query. The final HP does not measure the effect of changing the allowance.

Both campaigns cleared at 9,200 points after one arena 15 retry. Both lost in wave two of arena 15 after the throw tests. The retry restored 180 HP and 4,600 points. All eight throws per setting completed for 35 HP each, four in Tulip and four on the first arena 15 attempt. No throws were repeated on the retry. Each setting also recorded a release and reacquisition in both arenas. No pressure violations or unchecked same-move follow-through were flagged.

| Mode | Arena and attempt | End HP | Throws | Active cycles | Entry cycles | Multi-target ticks | Native secondary | Side secondary |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| Strict | Tulip | 57 | 4 | 2 | 2 | 10 | 7 | 18 |
| Strict | Arena 15 loss | 0 | 4 | 1 | 1 | 1 | 1 | 0 |
| Strict | Arena 15 retry | 103 | 0 | 2 | 0 | 15 | 9 | 25 |
| 10 mm | Tulip | 108 | 4 | 2 | 2 | 13 | 9 | 25 |
| 10 mm | Arena 15 loss | 0 | 4 | 1 | 1 | 0 | 2 | 1 |
| 10 mm | Arena 15 retry | 111 | 0 | 1 | 1 | 17 | 4 | 29 |

Strict retained the check on 32 post-KO queries and skipped all 32. The 10 mm run retained it on 22 and skipped 21. Both recorded four three-opponent damage ticks. Each run used the same final M14.11 executable. The 45 unit tests and all four final isolated M14.11 replays passed.

## Where the thresholds differed

Only five of 2,049 queries landed in the interval where the settings would make different decisions on the same geometry. Strict skipped 1.452, 3.785 and 9.666 mm gaps among 1,063 queries. The fallback was never run for these, so their potential damage is unknown. The 10 mm trial allowed two such queries among 986.

At tick 10566 a 3.659 mm gap passed with no same-tick hit. The next tick recorded a native hit for 28 HP. At tick 10848 a 5.326 mm gap produced a 6 HP side-view hit on slot 0 at 840.9 mm. Two other opponents each took 6 HP through native contacts at that tick. Strict would have skipped the slot 0 fallback for that sample. This does not predict later frames or total campaign damage.

Keep the experiment disabled in normal play. Strict is the more conservative candidate for a follow-up with another fighter and boss pair. Use the same recorded near-contact poses to compare both decisions. A single matched campaign pair is insufficient to choose a default.

## Repeat

Use the private M14.11 diagnostic build with LOCAL_ROLL=F, M149_CONTACT=1, TTT2_TF_DIAG=1, TTT2_TF_SELDIAG=1 and a fresh TTT2_TF_GAMEPLAY_TRACE path per run. Leave the wave override unset. Set TTT2_TF_SECONDARY_OVERLAP to strict or 10mm before launch. Use X+A after a short approach in waves one and two. Tap RB while two opponents are live. In wave three hold RB for 385 ms, release and tap again. Use A+B and X in crowds. Continue after Tulip and retry the current stage after a defeat.

```
python -B -m unittest discover -s port/tools -p "test_force_*.py"
python -B port/tools/check_force_overlap_campaigns.py --strict LOG1 TRACE1 --allow10 LOG2 TRACE2
```

The comparison validates Jun, Very Hard, boss pairing, transfer health, retry checkpoints, completed waves and pressure across attempts. A throw needs matched contact, 93 synchronized frames and 35 HP damage. A cycle needs an RB request, a different pinned target and the same surviving original opponent. Entry targets are counted separately. A release needs free movement with no target. A retap must select and pin an opponent. The checker examines up to eight following ticks within the same move after a skipped query.

The overlap decision differs only for projected gaps greater than zero and at most 10 mm. The original native query runs first. Allowed fallback queries still need collision and damage. Counts of secondary damage require a different live selection and the same surviving defender. Simultaneous damage counts a tick once even when three opponents lose HP.
