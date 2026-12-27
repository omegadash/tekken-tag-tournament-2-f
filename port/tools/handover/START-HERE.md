# Classic 20

The standalone offline build is on `tekken-force-classic`, following Classic 13 at 7afc670. Start with CLASSIC-FORCE.md for the launcher, CLASSIC-20.md for side-by-side measurements and VERIFICATION.md for the full test procedure.

## Build and play

Use your own supported US disc, Expanded 1.6.0 install and TTT2 TU3 game files. Run Import-Force.py and repeat with --check. Supply --tag-game if needed. Build.ps1 compiles and preserves the existing Play profile. Launch Play-Classic-Force.cmd and select TEKKEN FORCE. The arc under a soldier shares its stripe count with the rank gauge. The gold arrow marks the target.

## Implemented and checked

- Classic 14 and 15 cover handoffs, approach lanes, guarded links and close gate commands. Maintain the range and wake checks on every attack. Lei omits the prone transition. The Doctor can repeat a landed probe after the first dive.
- Classic 16 and 17 cover interrupted recoil, launch travel, the native backward walk and per-soldier stripes. Validate the loaded Combot records before selecting an animation. A standing block and low kick in the neutral Fortress opening travelled 358 and 793 units over eight ticks, matching the reference.
- Classic 18 and 19 cover held movement, preserving a lock across a crossing, two-fighter camera framing, illustrated screens and transition sounds. Darkness and Underground share Fallen Garden. Check an actual capture of the Doctor alongside the camera counters.
- Classic 20 passed all nine native test targets, 118 Python tests and checks on 770 attack powers across 35 fighters. Host tests covered 1,008 ID, outfit and difficulty combinations. Live tests sampled the roster, including all four difficulty openings. Jun cleared Backstreets on Normal. The four linked Easy campaigns earned three keys and defeated the Doctor, with six retries over 17 stage clears. The last result was 127,850 points and 79 HP.

## Recheck

Use PowerShell 7.4 and Python. The linked test is QA/Progression.ps1 -Difficulty Easy -RetryLimit 18 -TimeoutSec 2400 -CaptureFinal. To audit a completed set, supply all four directories in order with -Completed. Use QA/Compare.py --chapter 3 --pressure --spacing --ticks 1100 for soldier pairs and --gate-summary --ticks 500 for gates. Pass the private Expanded recording first and then the matching QA profiles.

The native models, animations, collision and arenas still differ from Expanded. Watch the late rank-two Fortress flank, Darkness partners after a launch, the Doctor's short probes and foreground overlaps. The gate HP error fell while the soldier HP error increased in these comparison windows.

Keep local game data, generated files, binaries, profiles, recordings, logs and recovery archives private. Preserve earlier handovers. Include a documentation-only ZIP in every project commit and verify the private recovery ZIP. Do not push or merge without authorization.
