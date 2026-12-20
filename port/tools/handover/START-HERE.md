# Tekken Force M14.16 · Jun reach review

## Resume

Use tekken-force-m1416-reach from M14.15 at ceacbfb. Check branch and Git status first. Read BUILDING.md and port/tools/tekken_force_roadmap.md. No reach, hit eligibility, attack scheduling or damage tuning. Keep strict overlap by default, concurrent attacks disabled and previous builds and profiles intact. Use M14.14 for ordinary play. M14.16 adds optional private diagnostics. Include a fresh documentation ZIP and verify the private recovery archive for each commit. Keep assets, logs, saves, executables, diagrams and captures private. Do not push or merge without authorization.

## Conclusion

Likely visual separation at the secondary hit. The M14.15 capture does not establish pixel contact. It contains floor poses and body cores but lacks the full joints and synchronized video needed to settle that exact frame. The original screenshot shows the exchange with impact effects and no simulation tick.

At Jun tick 32742, arena 15 wave 3, move 102746472 frame 30, the native hit knocked out the primary. The fallback removed 28 HP from the secondary, 78 to 50. The four rejected projected gaps were 486.331, 245.333, 0.532 and 0.142 mm. The next query passed at -0.194 mm. Gameplay roots were 3,018.41 mm apart. The matching displayed floor positions were 1,657.83 mm apart using the following row with poseTick 32742. Neither distance measures limb contact.

## Joint analysis

A new Very Hard Jun trial used A+B followed by X on Tulip. Nine frame-30 samples matched the two-shape kick and a live approaching opponent in the same posture and frame as the original. Move addresses change between loads. Match posture, frame, shapes and core offsets. The attacker core error limit was 10 mm relative to the floor travel direction. The defender limit was 0.1 mm relative to facing. Reject a mapped hip more than 5 mm from the original contact floor pose. In each case the first original attack segment matched joint 19 from the previous two model ticks within 0.01 mm.

Rotate and translate without scaling. Compare the shin and foot against the opponent using the rig spheres from GripVolumes. Interpolate sphere centers linearly between the sweep endpoints and minimize separation over that interval. The nine estimates left 93-100 mm of daylight in the X/Y side plane and 143-160 mm in 3D. These are model estimates, not confidence bounds. The side plane ignores camera pitch and perspective. Spheres approximate limbs and omit clothing. Reconstructed collision gaps ranged from -28.31 to +10.68 mm, so the exact original margin cannot be reproduced. Even the two samples with positive native clearance left a visual proxy gap.

In a separate directly measured Tulip hit at tick 7023, Jun dealt 28 secondary damage at 2,803 mm on frame 27. Native clearance was 470.29 mm. The swept leg and opponent spheres were 547.57 mm apart in 3D. This confirms a related depth-separated hit. It does not duplicate frame 30.

## Repeat

Use the trace switches in BUILDING.md with a new file per stream. Leave TTT2_TF_SECONDARY_OVERLAP unset. Keep the original and diagnostic pairs together. The checker targets these recordings and expects the same player address in both. Each reach line is either an untransformed query or a joint sample. Match the last model publication per fighter and tick.

```
python -B port/tools/check_force_jun_reach.py ORIGINAL_LOG ORIGINAL_JSONL PROBE_LOG PROBE_JSONL PROBE_REACH
python -B -m unittest discover -s port/tools -p "test_force_*.py"
```

Both host targets and all 60 Python tests passed. The diagnostic build cleared four Tulip crowd waves at 3,600 points and 143 HP. It recorded 13 multi-target damage ticks, 508 skips in 554 checks and no attack ownership or pressure violations. All 31 post-KO checks skipped. The trial ended before the boss.

Next capture the exact game camera and presented frame ID with each joint sample. Compare the on-screen foot and guard before impact effects. Do not derive a reach cap from root distance alone.
