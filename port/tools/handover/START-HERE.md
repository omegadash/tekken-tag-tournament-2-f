# Classic 7

Continue on `tekken-force-classic` after Classic 6 at 9963970. This is the standalone offline port. Start with CLASSIC-FORCE.md for the launcher, CLASSIC-7.md for measured results and VERIFICATION.md for the tested builds. The older parent branch history in port/tools/tekken_force_roadmap.md belongs to the two-arena project.

## Build and play

Use your own Expanded 1.6.0 installation, supported US disc and TTT2 TU3 files. Run Import-Force.py with the Expanded folder, then repeat with --check. Use --tag-game for a nondefault Game folder. Run Build.ps1 and open Play-Classic-Force.cmd. Pick TEKKEN FORCE. Rebuilding preserves Play settings and keys. The source distribution excludes game data, generated headers and executables.

## Current checks

All nine CTest targets and 109 Python tests passed. The importer verified three private headers and 770 attack powers across 35 fighters. Use PowerShell 7.4 and Python on PATH.

- Compare an Expanded recording and private Classic traces with QA/Compare.py --chapter 3 --spacing --pressure --ticks 1100. Get a new trace with QA/Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Sustained -Chapter 3 -TimeoutSec 240. Add -ObserveInput NEUTRAL for guard or -RankPair 3 for a late pair. Check matching input and starting HP. CLASSIC-7.md covers all nine samples.
- The late Darkness opening matched the first four commands and contact ticks. The Fortress guard matched one hit, 13 blocks and 118 HP. The rank-three Fortress pair stood on opposite sides for 394 of 838 shared ticks, up from zero in Classic 6. Expanded recorded 655.
- Confirm actual enemy interceptions in the classic-friendly events. They can produce a soldier KO and time gain but must award zero score. Never count them as incoming player hits. The neutral Fortress reference includes three partner KOs that were absent in Classic 7.
- Jun cleared Backstreets on Normal without retries, finishing with 86 HP, one heal and 20,700 points after the tally. Strict verification passed over 4,478 stage ticks with no framing misses. The separate Play profile stayed at zero. The complete linked three-key and Doctor clear was on Classic 6. QA/Progression.ps1 -Difficulty Easy runs the longer campaign sequence. Supply the previous QA folders in order with -Completed to resume or check them. QA/Smoke-Moves.ps1 checks selected motions. For a live throw use QA/Smoke.ps1 -Goal Throw -TimeoutSec 240 and QA/VerifyThrow.py.

## Remaining work

Look at the later partner sequences and the depth and timing of the approach. The first right kick in late Darkness hit a different body region. The standing Darkness replay had nine blocks against twelve in Expanded. Native animation, hit shapes and turn decisions can diverge even when the first inputs match. A torso projection check does not detect occlusion.

Keep game files, generated headers, builds, logs, profiles, recordings and Git recovery archives private. Preserve previous handovers. Include a fresh documentation-only handover ZIP in each commit and verify the private recovery archive. Do not push or merge without authorization.
