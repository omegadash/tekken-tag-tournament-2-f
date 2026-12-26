# Classic 5

Continue on `tekken-force-classic` after Classic 4 at fa8b9c6. Read CLASSIC-5.md for the matched encounters, CLASSIC-FORCE.md for controls and VERIFICATION.md for build coverage. Keep the standalone play profile separate from QA.

## Build and test

Use your local Expanded 1.6.0 installation, US disc and TTT2 TU3 files. Run Import-Force.py before compiling. The generated attack table now includes animation duration. Use --tag-game for a nondefault TTT2 location. Run Import-Force.py --check and Build.ps1. Launch Play-Classic-Force.cmd and choose TEKKEN FORCE.

Nine CTest targets and 87 Python tests passed. The importer verified 770 powers across 35 fighters and 18 soldier clips. Use QA/Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Sustained -Chapter 3 -TimeoutSec 240 for the Fortress opening. Add -ObserveInput NEUTRAL to check standing guard or -RankPair 2 for the later pair. QA/Compare.py --sustained --chapter 3 --ticks 1100 accepts a private Expanded recording followed by one or more matching QA folders. Add --pressure for individual inputs. Check horizontal input mismatches and starting HP. A successful observation can end in defeat.

## Next work

The lead in the later Darkness encounter now repeats the right kick at tick 183. Later handoffs, close-range damage, the gap after the Fortress partner's kick and standing guard still differ. Verify the sweep, rising kicks and second kick in live play. The running kick starts eight frames late. Camera checks still flag frames during longer encounters. No complete Classic 5 campaign was recorded. Check the Doctor and earn keys from zero in an isolated profile.

Keep game content, generated headers, builds, saves, recordings, logs and Git recovery bundles private. Include an updated documentation-only ZIP with each commit and verify the local recovery archive. No push or merge without authorization.
