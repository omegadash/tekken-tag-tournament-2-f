# Tekken Force M14.11 · Secondary overlap experiment

## Resume

Use tekken-force-m1411-overlap based on M14.10 at d1d7693. Check Git status and branch first. Read BUILDING.md and port/tools/tekken_force_roadmap.md. M14.5 remains the playable build. The experiment defaults to off. Preserve all tested builds and profiles. Keep concurrent attacks disabled. Include a documentation ZIP and verify the private recovery archive for every commit. Keep game assets, profiles, diagnostic executables, captures, traces and private history local. Do not push or merge without authorization.

## Scope

Set TTT2_TF_SECONDARY_OVERLAP before launch to strict or 10mm on an isolated build. Leave it unset to retain existing behavior. The value is read once per process. Unknown values also disable the experiment. Native successes always return before the overlap test. The test applies only to a player fallback query against a secondary opponent. It leaves the primary, enemy attacks and moves begun without a lock alone.

The test clips the original attack segments to the heights of the 14 hurt volumes and projects onto the camera right axis. If all gaps exceed the allowance, it returns the original native miss before any geometry is changed. A pass still requires the existing side-view query to succeed. The check ignores depth and perspective. It does not measure pixel contact.

## Evidence

The compiled helper matched the independent offline measurements to within 0.01 mm across the 24 archived damaging side contacts. Strict allowed 20. The 10 mm setting allowed 21, including the 8.64 mm gap. Both rejected the 364.78 mm gap at 2,953.3 mm and the two gaps at 1,791.6 mm. The 12 archived native damage samples bypass this test by design. This is a replay of individual queries, not a prediction of a complete fight.

The first live Jun trials each showed a bypass. At ticks 2589 and 2701 in trials 1 and 2 respectively, a primary KO removed the lock. An unchecked side hit followed one tick later. The final code remembers the former primary across consecutive queries in the same move while the former primary is inactive. It never restores the HUD lock. The history resets on stage transitions, controller reset, interrupted life, a different move, a frame discontinuity or a gap in queries. A new selection takes precedence. The replay checker detects both earlier failures.

## Final isolated trials

All four trials used the same diagnostic binary with Very Hard pacing and separate profiles. Each cleared Tulip wave three with four removals and 1,200 points. No pressure violations were flagged. The settings used different encounters and timing. The totals do not compare balance or damage rates.

| Trial | Fighter | Mode | HP | Native secondary | Side secondary | Multi-target ticks | Post-KO queries |
|---|---|---|---:|---:|---:|---:|---:|
| 5 | Jun | strict | 171 | 0 | 15 | 12 | 8 |
| 6 | Jun | 10mm | 110 | 6 | 3 | 2 | 15 |
| 7 | Kazuya | strict | 147 | 3 | 4 | 6 | 0 |
| 8 | Jun | off | 153 | 5 | 4 | 2 | 0 |

The secondary counts require a different live target selected, a stable surviving victim and damage on a matching contact tick. Post-KO queries are counted separately. Of 23 retained queries, 22 skipped the fallback and one proceeded to the normal test. Query skips include ordinary misses. They are not a count of prevented hits. Trial 6 tick 3485 skipped a 96.81 mm gap. At 3486 the same move overlapped by 155.28 mm and dealt damage with the lock still active. No unchecked follow-through was found in the final runs.

## Repeat

Use the private M14.9 diagnostic setup with M149_CONTACT=1, LOCAL_M145_START=3, TTT2_TF_DIAG=1 and a new TTT2_TF_GAMEPLAY_TRACE file. Approach for 480 ms above 1,600 mm and for 110 or 265 ms closer in. Alternate A+B and X. Run the controls and camera host tests, then the replay suite. Match --mode to the process setting.

```
python -B -m unittest discover -s port/tools -p "test_force_*.py"
python port/tools/check_force_overlap.py LOG TRACE --mode strict
python port/tools/check_force_overlap.py LOG TRACE --mode 10mm
python port/tools/check_force_overlap.py LOG TRACE --mode off
```

Both host tests and 40 Python tests passed. The parser rejoins numeric records interrupted by known input and wait messages. Unknown interruptions fail. Original evidence stays unchanged. The live checker reviews the next eight ticks for damage on the same move and generation. It requires private geometry diagnostics.

## Remaining work

Keep the feature off by default. Compare the same approach timings across both settings, test throws and deliberate unlocks, and run complete campaigns across both arenas before choosing a tolerance. Preserve the single attack owner.
