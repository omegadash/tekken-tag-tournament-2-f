# Classic 3

Continue on `tekken-force-classic` after Classic 2 at 593ddd3. Read CLASSIC-3.md for the direct Expanded measurements, CLASSIC-FORCE.md for controls and VERIFICATION.md for build and test scope. Keep saved progress separate from QA. Preserve earlier handovers.

## Build and test

Use the supported local Expanded 1.6.0 installation, its US disc and TTT2 TU3 files. Run Import-Force.py with --tag-game for a nondefault game directory. Reimport before compiling because classic_scripts.h now includes the soldier table. Build.ps1 runs eight CTest targets and updates Play. Start with Play-Classic-Force.cmd and select TEKKEN FORCE.

All eight CTest targets and 77 Python tests passed. The private importer matched 770 powers across 35 fighters. Xiaoyu's Normal opening comparisons cover all four stages, the Doctor and four independent gate starts. QA/Compare.py --travel reports displacement. QA/Verify.py --strict --soldiers checks attack ownership against the native clip decisions.

Jun cleared the first three stages on Normal with three keys and lost to Heihachi in the Fortress. The strict checks passed through Darkness. All 39 soldier attack selections used the checked entries across both slots. The recorded damage matched for 263 contacts. The final recoil changes were tested in separate fights. There is no continuous five-stage Classic 3 clear on record.

## Next work

Complete a five-stage run with the final build and earn three keys from zero separately. Check Doctor startup, the Darkness boss's first contact, repeated palm attacks, the running kick and responses during throws, airborne hits and recovery. Verify actual contact for the two low actions 355 and 3808. Check more fighters and difficulties. Keep TTT2 movement safeguards and confirm differences with recorded inputs before changing damage.

Keep all game content, generated data, builds, logs, captures, saves and local Git bundles private. Include an updated documentation-only ZIP with every commit and verify the private recovery archive after committing. No push or merge without authorization.
