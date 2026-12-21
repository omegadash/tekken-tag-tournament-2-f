# Tekken Force M14.17 · Synchronized reach captures

## Resume

Use tekken-force-m1417-frames based on M14.16 at 2e22cde. Check branch and Git status first. Read BUILDING.md and port/tools/tekken_force_roadmap.md. Use the preserved M14.14 build for ordinary play. M14.17 adds optional diagnostics. Keep strict overlap enabled and concurrent attacks disabled. Preserve every tested build and profile. Include the documentation ZIP and verify the private archive on every commit. Keep game files, frame captures, traces, generated pages and builds private. Do not push or merge without authorization.

## Findings

Jun can damage a secondary opponent while her kicking foot is visibly clear. The leg alone does not explain every contact. Other parts of her body can overlap the opponent and the second attack segment also contributes to the native query. Do not infer a global reach limit from root separation.

The original arena 15 tick 32742 at 3,018.4 mm has no synchronized framebuffer. Its 28 damage and 0.194 mm projected overlap remain logged facts. The M14.16 limb comparison was an estimate. New runs sample the move directly and cannot retroactively recover that frame.

Five Very Hard trials recorded 3,806 frames and 23 verified 28-HP secondary contacts. Ten showed estimated shin and foot clearance in all three sampled views. Arena 15 wave 4 hits at 3,000.5 and 3,164.8 mm showed projected overlap in all three views, both on frame 28. The original frame 30 hit was not reproduced. A separate Tulip boss framing warning needs review at tick 11161.

All 1,195 unique camera matches placed the rendered pose one tick behind the swap tag. The 13 remaining damaging contacts showed projected overlap in at least one view. Two additional controls had no HP loss. Counts are per defender. The first three trials cleared Tulip's four crowd waves. The fourth exhausted the 900-frame cap and was stopped during the boss. The fifth cleared Tulip and four waves in arena 15, ending with 45 HP before the final boss. Single attack ownership was preserved. All 65 Force unit tests passed.

In trial five, compare ticks 18983 and 18519 respectively. Strict overlap depths measured 291.126 and 111.210 mm. The projected leg crossed the red opponent's outline, with effects and blur obscuring the contact point. The estimated swept 3D gaps were still positive at 367.0 and 341.7 mm. The screen view alone cannot establish 3D contact. Neither example matches the original marginal overlap.

The fifth trial's Tulip boss hit at tick 11161 reduced HP from 89 to 79 with the boss torso outside the frame. The previous visible position at torso height projects near x=1300 on a 1280-wide image. No kick capture covers that tick. Review camera tracking separately before declaring the route clear of offscreen damage.

## Reading the evidence

For the first Jun trial, compare poses 5664-5666 (presents 7685-7687). The right kicking foot extends left while the secondary white Combot is by Jun's body. The secondary lost 28 HP at a root separation of 1,359.2 mm. The estimated gap between the projected shin/foot and opponent spheres was 72, 88 and 113 pixels. Body overlap and the other attack segment need separate analysis. At tick 4045 the same metric showed overlap in all three frames. The third trial at tick 7160 recorded a 28 HP secondary hit at 1,838.9 mm with positive estimated gaps of 56, 78 and 103 pixels.

Use tick 3017 of the first trial as a control. Frame 30 registered side contact at 2,863.8 mm with no HP loss. The foot crossed the opponent's outline before the contact tick. Its three signed estimates were -34, -10 and +18 pixels. Zero damage does not prove a miss. The repeat trial also registered a zero-damage 2,875.3 mm contact on frame 28.

## Reproduce

Follow BUILDING.md for per-run subdirectories and trace variables. On Very Hard use Jun and a short directional approach, A+B then X in a crowd. Run the checker with a path prefix such as private/run1/load1. Keep the frames directory beside the generated page. Switch joints off to see the original front buffer. The viewer uses local files only.

```
python -B port/tools/check_force_reach_frames.py PREFIX --review --controls
python -B -m unittest discover -s port/tools -p "test_force_*.py"
```

The filename records the simulation tag at swap submission and both swap and present numbers. The renderer can lag the simulation. The checker infers an offset from unique native camera matrices matched to actual draw constants within five ticks. Repeated matrices cannot vote. All three images must have the expected camera and consecutive swap and present numbers. The first attack segment must match joint 19 at the prior two ticks within 0.01 mm. Match the defender by identity, generation and HP. Count only surviving secondary opponents and selected-target side contacts with a strict check. Two early samples failed the ankle match and were excluded.

The pixel metric projects the existing GripVolumes samples through the recorded camera and approximates each sphere with a circle. It does not measure mesh outlines, clothing, motion blur or occlusion. Read consecutive frames as sampled views, not continuous proof. The joint overlay uses the last published model for the matching tick. Rendering and simulation can still differ during a blend.

Next investigate which attack segment is responsible at the verified separated-foot events. Inspect the original and transformed geometry against the displayed leg, torso and guard before changing eligibility. Preserve native hits and legitimate multi-target attacks.
