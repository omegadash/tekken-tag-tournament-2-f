# Classic 4

Continue on `tekken-force-classic` after Classic 3 at 3df7fb6. Read CLASSIC-4.md for the direct Expanded comparisons, CLASSIC-FORCE.md for controls and VERIFICATION.md for the precise build used in each test. Keep the standalone play profile separate from QA.

## Build and test

Use a supported local Expanded 1.6.0 installation, the US disc and TTT2 TU3 files. Run Import-Force.py before compiling to regenerate the private soldier data, including 3811 and the new 305. Use --tag-game for a nondefault TTT2 location. Check with Import-Force.py --check. Build.ps1 runs nine CTest targets and updates Play. Start with Play-Classic-Force.cmd and choose TEKKEN FORCE.

All nine CTest targets and 77 Python tests passed. The importer reproduced 770 matches across 35 fighters. The soldier pool has 13 checked entries. QA/Compare.py --pressure measures separate inputs, animation changes and contacts for both soldiers. QA/Smoke.ps1 -Goal Observe -Xiaoyu -Chapter 3 -RankPair 2 starts the first later Fortress pair. Use rank 3 for the other Fortress pair or the later Darkness pair in chapter 2. The four normal openings and later pairs use individual QA starts.

On Normal the lead Fortress sequence started within one tick per input and the partner was one to two ticks late. Classic 4 landed six or seven damaging hits in the first 400 ticks across two builds. Expanded landed seven. Partner pressure in Darkness is still late. The new native running kick starts eight frames after Expanded's. See the comparison before treating attack windows as equivalent contact behavior.

## Next work

An earlier Classic 4 build cleared three stages with Jun and three saved keys, then lost to Heihachi. The soldier checks passed. Strict verification flagged 2 and 21 ticks outside the view in Badlands and Darkness. Check the camera during falls, revisit the later pairs and the partner's recovery in Darkness, and verify a full campaign on the final build. Check earning keys from zero, the Doctor's first move, guard and air reactions, other fighters and other difficulty levels.

Keep all game content, generated data, builds, logs, captures, saves and local Git bundles private. Include an updated documentation-only ZIP with every commit and verify the private recovery archive after committing. No push or merge without authorization.
