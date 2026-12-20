# Tekken Force M14.10 · Secondary hit alignment

## Resume

Use tekken-force-m1410-alignment based on M14.9 at c95ab99. Check Git status and branch first. Read BUILDING.md and port/tools/tekken_force_roadmap.md. M14.5 remains the playable build. This milestone adds offline analysis and tests only. Preserve all tested builds and profiles. Keep concurrent attacks disabled. Include a documentation ZIP and verify the private recovery archive for every commit. Keep builds, game assets, captures, traces, profiles and private history local. Do not push or merge without authorization.

## What caused the 2.95 m hit

At tick 1668 in the M14.9 wave-three trial, Jun hit slot 0 for 28 HP during A+B. Another opponent was selected. The native query missed. The fallback rotated the attack into the camera plane and repositioned and rotated the defender at the same radial separation. Both adjustments were necessary for this contact.

| Same-tick geometry | Minimum horizontal clearance in mm |
|---|---:|
| Original attack and defender | 1,831.9 |
| Original projected onto the camera right axis, ignoring depth | 364.8 |
| Adjusted attack against original defender | 423.4 |
| Original attack against adjusted defender | 1,329.9 |
| Both adjusted | −72.3 |

Positive clearance means a gap. Negative clearance means overlap. Each attack segment is clipped to the height of each of the 14 hurt volumes before measuring the nearest horizontal distance to its center and subtracting its radius. Projection uses the line between the aligned roots as the camera right axis. These measurements use the actual collision records. They cannot establish mesh contact or the precise pixel gap under perspective.

## Controls

Two new isolated Very Hard Jun trials used copies of the M14.9 diagnostic executable, started at Tulip wave three, with separate profiles. At range above 1,600 mm approach for 480 ms. Closer in, approach for 110 or 265 ms, then use A+B and X. Neither new trial used slow capture. Both cleared four enemies for 1,200 points. The pressure checker flagged no violations in any of the three samples. The 34 Python tests passed.

| Replay | HP at gate | Native | Side-view | Side-view with projected gap |
|---|---:|---:|---:|---:|
| M14.9 trial 2 | 180 | 6 | 2 | 1 |
| M14.10 trial 1 | 171 | 2 | 12 | 0 |
| M14.10 trial 2 | 168 | 4 | 10 | 3 |

Counts are secondary damage events, one per defender and tick. The audit requires a different live selection, a stable, live, post-entry victim and an HP decrease. It excludes lethal removals and unlocked hits. The native and fallback geometry agreed with the recorded query paths within the 0.2 mm numerical check.

Trial 1 at 2,613.5 mm had projected overlap of 135 and 191 mm. Trial 2 at only 1,791.6 mm had gaps of 258 and 156 mm on ticks 1799 and 1805. Tick 2948 had a much smaller 8.6 mm gap at 2,047.1 mm. The original M14.8 hit at 2,051.8 mm has no captured body geometry and cannot be classified from this near-distance example.

## Repeat

Use a matching private log and gameplay trace for each replay. The diagnostic build needs M149_CONTACT=1, LOCAL_M145_START=3, TTT2_TF_DIAG=1 and TTT2_TF_GAMEPLAY_TRACE set to a fresh private file. The playable build does not emit geometry. The diagnostic log records tick, defender, query path, move, frame, segment count, the two XYZ roots, XYZ endpoint pairs and 14 six-value hurt records. Keep the log private.

```
python -B -m unittest discover -s port/tools -p "test_force_*.py"
python -B port/tools/check_force_alignment.py LOG TRACE
```

## Next test

In an isolated comparison build, test a projected-overlap requirement only for fallback hits by the player against unselected secondary opponents. Preserve native hits, the selected target, enemy attacks and single attack ownership. Compare zero tolerance with a small allowance for near misses. Check the following frames for delayed contact, clustered and separated targets, a second fighter, throws and KO transitions before enabling any change. A fixed distance cap would miss the 1.79 m cases and could discard legitimate longer hits.
