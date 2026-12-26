# Classic 2

Continue on `tekken-force-classic` after the gameplay update at 8acaad7. Read CLASSIC-2.md, CLASSIC-FORCE.md, VERIFICATION.md and the roadmap. Keep the previous builds, play profile and handover ZIPs intact.

## Build and test

Run Import-Force.py with the local Expanded 1.6.0 installation and its supported US disc. Use --tag-game for a nondefault TTT2 Game directory. The TU3 move data and optional guest combat packs improve coverage. Build.ps1 compiles the private copy and Play-Classic-Force.cmd launches it. Select TEKKEN FORCE in the main menu.

The seven CTest targets and 77 Python tests passed. Xiaoyu on Normal was compared against each stage opening, the four gate fights and the Doctor. Reference starts used isolated stages and gate setups. The command matcher found 770 attack powers for 35 fighters with the installed data. Clean standing jab displacement now measures about 722 units. The Doctor's tested launch covers 1,668 units, with a shorter native flight. The KO slot stays reserved for at least 104 ticks.

Jun cleared five stages in one three-key campaign at 129,580 points and 118 HP. The strict verifier passed all five stages and all 270 measured contacts matched the reference arithmetic. The last in-flight attack correction was tested in two live stages. The final boss changes were checked in isolated gate fights. See VERIFICATION.md for build coverage.

## Next work

Repeat the complete campaign on the last binary. Earn three keys from zero and test alternate fighters and difficulties. Improve the Doctor's opening and landing time, gate attack selection, the second soldier's limited inputs, throw reactions and locked movement. Check contact positions and recovery before changing raw damage. TTT2 keeps its own moves, animation, character models and scenery.

Keep game content, generated tables, probes, private logs, recordings, profiles, executable files and local Git bundles outside Git. Add a documentation-only handover ZIP to each commit and verify the separate recovery archive after committing. No push or merge without authorization.
