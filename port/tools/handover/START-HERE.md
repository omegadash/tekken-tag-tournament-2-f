# Tekken Force M14.15 · Default overlap route

## Resume

Use tekken-force-m1415-route based on M14.14 at 18f909d. Check branch and Git status first. Read BUILDING.md and port/tools/tekken_force_roadmap.md. This milestone adds replay checks and evidence only. Use the M14.14 build with TTT2_TF_SECONDARY_OVERLAP unset. Keep concurrent attacks disabled. Preserve tested builds and profiles. Include a new documentation ZIP and verify the private recovery archive for each commit. Keep game assets, builds, captures, logs and saves private. Do not push or merge without authorization.

## Test

Ran copies of the isolated M14.14 executable with separate profiles, automatic boss draws and scripted pad input on Very Hard. No overlap, wave or boss override. Double-tapped up and down and held the second tap for 340 ms. Cycled targets and tested release and reacquisition. Jun used approaches into X+A, A+B and X in crowds, alternating X and Y and advancing attacks against bosses. The Ogre run used punch strings and directional kicks.

Jun cleared both arenas on Very Hard at 9,200 points and 45 HP with strict overlap enabled by default. Both boss fights recorded steps in both depth directions and zero secondary checks. Across all Jun attempts, strict skipped 1,242 of 1,343 queries and preserved 31 multi-target damage ticks. No attack ownership or pressure violations were flagged.

| Arena | Boss | Attempts | Clear HP | Skips / queries | Multi-target ticks | Crowd steps | Boss steps |
|---|---|---:|---:|---:|---:|---:|---:|
| Tulip | Hwoarang | 2 | 22 | 854 / 932 | 23 | 7 | 2 |
| 15 | Lei Wulong | 1 | 45 | 388 / 411 | 8 | 6 | 2 |

Jun lost the first Hwoarang fight and retried Tulip at 180 HP. The second arena started with 52 HP and 4,600 points. The checker recorded 23 and 16 nonlethal boss damage ticks respectively. All 33 post-KO checks were skipped. No unchecked follow-through was flagged. All 57 Python tests passed.

The separate Ogre trial ended after four wave-three defeats on Tulip. It recorded 46 multi-target ticks including two triple hits and two windups canceled during depth changes. Exclude it from the full route totals.

Three Jun secondary hits at or beyond 2.6 m each dealt 28 HP. The longest occurred at arena 15 tick 32742, move 102746472 frame 30, at 3.018 m with only 0.194 mm projected overlap. The same move at frame 27 reached 2.652 m at tick 35140 with 170.110 mm overlap. Prioritize tick 32742 for visual review. The 2.6 m reporting threshold is diagnostic only.

## Review

At Jun tick 10466 in the first Tulip wave-four attempt, a secondary opponent lost 28 HP at a root separation of 2.661 m. Two ticks earlier strict had skipped a query. On contact the new projected gap was -185.653 mm, so the overlap rule permitted the fallback. The opponent was about 2.51 m along and 0.89 m across the stage from Jun. The nearest saved images are roughly two seconds away. Capture synchronized frames and the untransformed attack and hurt volumes for this move (100977000, frame 28) before judging visual reach. Distance between roots alone does not establish an invalid hit.

## Repeat

Set TTT2_TF_DIAG=1 and TTT2_TF_SELDIAG=1. Set TTT2_TF_GAMEPLAY_TRACE to a new absolute JSONL filename. Keep stderr and the trace together. Confirm the overlap environment variable is absent before launch. The log establishes the effective allowance but cannot distinguish an unset variable from explicit strict mode.

```
python -B port/tools/check_force_strict_route.py LOG TRACE
python -B -m unittest discover -s port/tools -p "test_force_*.py"
```

The checker requires both arena clears, correct transfer and retry life, score and encounter order. It checks single strike ownership, pressure and post-KO follow-through across attempts. Count a depth change only if accepted travel and net root movement in the same direction both exceed 180 mm during a continuous step. That threshold matches the strike depth limit. A multi-target tick requires damage to at least two surviving opponents backed by contact from the same source. A secondary contact need not cause damage. Skips are rejected fallback checks. Boss hit counts exclude lethal blows.
