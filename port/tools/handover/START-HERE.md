# Classic 13

Continue on `tekken-force-classic` after Classic 7 at 9a22808. This branch is the standalone offline mode. Start with CLASSIC-FORCE.md for the launcher, CLASSIC-13.md for measurements and VERIFICATION.md for the current test procedure.

## Build and play

Use your own supported US disc, Expanded 1.6.0 installation and TTT2 TU3 game files. Regenerate the three ignored headers with Import-Force.py and repeat with --check. Use --tag-game if the game directory differs from the default. The current build checks for the new rank labels. Run Build.ps1 and open Play-Classic-Force.cmd. Select TEKKEN FORCE. Rebuilds preserve the settings and progress in Play.

## What to check

- The new rank tabs identify each active soldier and show the seconds awarded for a KO. The key ring tracks campaign progress. Underground now shares Fallen Garden with Darkness. Heavenly Garden hid the entire fight. Check actual captures alongside projected torsos.
- Normal Xiaoyu observations cover nine soldier fights and all five bosses. The first four contacts in the late Darkness pair matched the reference ticks and damage. The late Fortress pair held opposite sides for 680 of 948 shared ticks against 686 in Expanded. The Doctor's opening dive dealt 25 at tick 83 in both games. Its later moves diverge.
- The independent input and damage checks matter. A prior build cleared all the stages but took an uncommanded entry hit while rising. Protect incoming collision as well as CPU decisions and leave the player's get-up inputs active. Test standing guard, follow-throughs, allied damage and timed throw scoring separately.
- Native tests passed on all nine targets and the Python suite passed 115 tests. The importer matched 770 powers for 35 fighters. The Normal Backstreets clear used Jun. Hard and Very Hard were opening checks only.
- Four linked Jun runs on Easy earned progress 1, 2, 3 and 4 using one executable. All 17 clears passed verification, including the Doctor. Two Fortress retries occurred across the first three runs. The last run finished without retries at 137,350 points and 110 HP.

## Recheck

Use PowerShell 7.4 and Python. QA/Progression.ps1 -Difficulty Easy -RetryLimit 18 -TimeoutSec 2400 -CaptureFinal runs the complete linked route. To audit earlier completed runs, supply the folders in order with -Completed. For observations use QA/Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Sustained -Chapter 3 -TimeoutSec 240 and QA/Compare.py --spacing --pressure --ticks 1100. See CLASSIC-13.md for the other probe options.

Areas for further measurement include the timing of later attacks after a knockdown, late gate boss sequences, enemy interceptions, the excess time spent close to the player and attack pauses against idle players. Native TTT2 models and arenas remain in use. Comparisons reflect specific characters, difficulties and inputs.

Keep local game files, generated content, builds, recordings, profiles, logs and recovery archives private. Preserve older handovers. Include a new documentation-only handover ZIP in each commit and verify the private recovery archive. Do not push or merge without authorization.
