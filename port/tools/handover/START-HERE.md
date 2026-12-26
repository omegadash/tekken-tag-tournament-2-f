# Classic Force gameplay parity

Continue on `tekken-force-classic`. This change follows cb7e21a. Read CLASSIC-FORCE.md, PARITY.md, PORT-NOTES.md and VERIFICATION.md in the branch root. Check local Git status before editing. Keep the existing builds, profiles and earlier handovers intact.

## Build and launch

Run python Import-Force.py with the path of the local Expanded 1.6.0 installation and its supported US disc. Use Build.ps1 with the installed Windows toolchain base. Start Play-Classic-Force.cmd, confirm the local profile and choose TEKKEN FORCE. The port, its private generated data and the QA profiles are separate from the parent checkout.

## Results

The live Backstreets comparison used Xiaoyu on Normal. The first three enemy attack commands differed by 2, 1 and 15 ticks. The opening camera lock matched at 1,555. The camera controller matched all 11,931 one-step Backstreets observations. Jun cleared all five fights on the three-key QA profile, with 135,590 points, 115 HP, progress 4 and no player torso misses in 20,143 ticks. All 371 observed contact damage calculations matched the reference algorithm on the same inputs. Six CTest targets and 73 Python tests passed.

## Next work

Compare a broader sample of fighters, boss commands and difficulty levels. Check knockback, wake-up movement, late-stage crowd pressure and the timing of KO removal. Confirm timed damage on a live throw and follow the entire key progression on the new build. TTT2 collision, moves and reactions still change contact locations. Original stage assets, soldier models and cinematics are separate work.

Keep generated tables, game files, captures, logs, profiles, executables, private probe data and Git bundles outside Git. Include a documentation-only handover ZIP in each commit and verify the private recovery archive. Only push or merge when authorized.
