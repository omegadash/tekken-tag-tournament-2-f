# Classic 6

Continue on `tekken-force-classic` after Classic 5 at 05c87b0. This is the standalone offline port. Read CLASSIC-FORCE.md for the launcher, CLASSIC-6.md for the Expanded comparisons and VERIFICATION.md for exact build coverage. The history below the parent branch heading in port/tools/tekken_force_roadmap.md describes the earlier project.

## Build and play

Use your own Expanded 1.6.0 installation, supported US disc and TTT2 TU3 files. Run Import-Force.py with the Expanded folder, then repeat with --check. Use --tag-game to specify a nondefault Game folder. Run Build.ps1 and open Play-Classic-Force.cmd. Pick TEKKEN FORCE. Rebuilding preserves Play settings and keys. No generated table, disc data or executable is distributed.

## Results and repeatable checks

All nine CTest targets and 104 Python tests passed. The importer checked 770 attack powers across 35 fighters and 18 soldier clips. The running kick and linked standing kick knock down the target. The same soldier can finish a missed jab and kick over a fall. Camera projection is measured independently after KO. The Doctor now probes before the opening dive.

Jun earned all three keys from zero in linked QA saves. She cleared all four stages and Underground on the final build with 133,500 points and 118 HP. Run one used Normal and the next three used Easy. The play profile stayed at zero. The verification notes distinguish the builds and earlier attempts.

Use PowerShell 7.4 with Python on PATH. QA/Progression.ps1 -Difficulty Easy runs the four campaigns. A prior set of QA folders in order can be supplied with -Completed. Verify.py checks retries, clock and score carry, gate and KO timing, direct entries, pitch, framing, tally, saved state and rewards. QA/Smoke-Moves.ps1 tests six selected motions. For a live throw run QA/Smoke.ps1 -Goal Throw -TimeoutSec 240 and pass its output folder to QA/VerifyThrow.py.

For the Normal Fortress opening run QA/Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Sustained -Chapter 3 -TimeoutSec 240. Add -ObserveInput NEUTRAL to check standing guard. Compare an Expanded recording and the new QA folder with QA/Compare.py --chapter 3 --sustained --ticks 1100 --pressure. Check matching inputs and initial HP.

## Limits

The port retains native movement, collision and animation differences. Later choices, distance, guard rates, some airborne attacks, wake timing and the Doctor's later attacks differ from Expanded. Only Jun cleared the full route in this set. Other fighters and difficulties were tested in openings. Torso projection does not check occlusion.

Keep game files, generated headers, builds, logs, profiles, recordings and Git recovery archives private. Preserve previous handovers. Include a fresh public documentation-only handover ZIP in each commit and verify the private recovery archive. Do not push or merge without authorization.
