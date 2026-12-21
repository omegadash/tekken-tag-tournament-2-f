# Tekken Force M14.18 - Jun's secondary kick segments

## Resume

Start on tekken-force-m1418-segments from M14.17 at 0209f09. Check Git status and branch first. Read BUILDING.md and port/tools/tekken_force_roadmap.md. Preserve the tested builds and profiles including Grip14. Use M14.14 for ordinary play. Keep strict overlap enabled and concurrent attacks disabled. Include a documentation-only ZIP in each commit and verify the private recovery archive. Keep all game files, logs, frames, generated pages, builds and Git bundles private. No pushes or merges without authorization.

## Finding

The second attack segment caused all ten 28-HP secondary hits where the projected shin and foot stayed clear in all three views. All ten were frame 26. The first segment sweeps right ankle joint 19 from tick t-2 to t-1. Its lower endpoint stayed 243.86 to 244.62 mm above the highest of the 14 hurt cylinders. The strict check and the side-view retry both preserve height. The recorded hit therefore required the second segment, a straight line from right hip joint 17 to ankle joint 19 at t-1.

Only one of these ten cases stayed clear across the full sampled bodies in all three views. Projected overlap elsewhere does not establish physical mesh contact. Full-body and limb distances use the GripVolumes sphere samples. Effects, occlusion, clothing and interpolation can change the visible outline.

## Evidence

Reused all five M14.17 Very Hard captures, totaling 3,806 frames. Each segment endpoint matched the recorded joint within 0.01 mm for each accepted query. The analysis requires one geometry record and one accepted zero-allowance check for that tick and defender, with the same primary as the recorded side hit. The native path missed. The strict check admits the pair using the smallest gap over both segments. The subsequent retry rotates the attacker and repositions the defender at the original radial separation. The trace contains the original geometry and outcome. Retry distances are estimates from rounded facing angles. The height exclusion is independent of those angles.

| Capture in run order | Damaging contacts | Ticks with shin and foot clear | No HP loss controls |
| --- | --- | --- | --- |
| 1 Tulip | 6 | 1385, 4899, 5666, 5778 | 3017 |
| 2 Tulip | 6 | 1866, 2343, 3432, 4122 | 3699 |
| 3 Tulip | 4 | 7160 | - |
| 4 Route | 1 | - | - |
| 5 Arena 15 | 6 | 18818 | - |

- At tick 4899 the full projected bodies had 17.7, 27.6 and 11.5 pixels of clearance. Segment 2 missed natively by 371.87 mm, passed strict by 46.59 mm and overlapped by about 248.92 mm after realignment. This is the clearest example for follow-up.
- At tick 5666 the estimated thigh gap at sweep end was 373.22 mm and the torso samples nearly touched. Segment 2 missed natively by 250.93 mm, passed strict by 243.74 mm and overlapped by about 86.79 mm after realignment.
- Of the 13 other damaging contacts with projected shin or foot overlap, 11 also required segment 2. Two defenders took damage at tick 5838 in run 2. Count each separately. In arena 15 at ticks 18519 and 18983 both segments could hit after alignment. The trace does not identify a winner there. The original frame 30 contact at 3,018.4 mm still lacks synchronized evidence.
- The zero-damage contacts are controls. At 3017 the retry reconstruction finds only the ankle sweep overlaps. At 3699 both overlap. Neither contact is evidence of damage. The same early ankle mismatches as M14.17 remain excluded at 1278 and 1761.

## What to test next

In offline substitutions the hip-to-knee link alone passed both checks in all ten separated cases. The knee-to-ankle link failed the strict check in all ten. The hip point alone passed both in nine. Routing the segment through the knee would still admit the thigh. Removing segment 2 would also discard hits with apparent overlap. Compare depth and visible alignment at 4899 against the other nine and the eleven overlapping controls before changing any rule. Preserve native hits and legitimate multi-target damage. The separate Tulip boss framing warning at tick 11161 in run 5 remains open.

## Verification

This was offline analysis only. No new game build, live encounter, combat change or concurrency change. Run from the source root with a private capture prefix per BUILDING.md.

```
python -B port/tools/check_force_reach_frames.py PREFIX --segments --review
python -B -m unittest discover -s port/tools -p "test_force_*.py"
```

All 73 tests passed. The five local segments.html pages reproduced all 25 M14.17 comparison windows, with unchanged frame paths, joint positions, gaps and damage. Navigation and overlay checks covered 75 frame references. Open the first page at #4899 or #5666. The green sweep and pink hip-to-ankle line use the sweep-end camera. The last three table rows are isolated offline comparisons. Omit --review to repeat measurements without creating a page. Existing pages are protected from overwrite.
