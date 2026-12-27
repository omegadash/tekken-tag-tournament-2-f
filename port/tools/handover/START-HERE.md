# Classic 30

The standalone offline build is on `tekken-force-classic`, following Classic 20 at 20a75a6. See CLASSIC-FORCE.md for play, CLASSIC-30.md for comparisons against the Expanded recordings and VERIFICATION.md for the tests and private recording commands.

## Build and play

Use your own US disc, Expanded 1.6.0 and TTT2 TU3 files. Generate the local tables with Import-Force.py and verify them with --check. Run Build.ps1 and launch Play-Classic-Force.cmd. The build preserves Play settings. Use Smoke.ps1 for isolated QA. Keep each run folder with its own executable, profile, trace and capture.

## Current build

- Classic 21–24 change private attack waits, flanking, hit regions, post-launch probes, guard branches and the retreat from a long support string. Average absolute error in the first partner input decreased from 24.86 to 12.86 ticks in seven paired samples. Remaining health error across nine openings increased from 9.22 to 12.11 HP.
- Classic 25 revises preparation and recovery for the four gate fighters. Check all hits in order. The first three palms line up within one tick and the fourth is absent. The Doctor still misses two light hits. A test change disrupted the later dive and was reverted.
- Classic 26–29 change stride, lock, recovery, native gait, temporary sleeve shaping, camera correction, arena effects and the time and score displays. Both GO run inputs can carry for up to nine ticks with forward held. Rank silhouettes reuse Combot. Underlying arenas, models and animations come from the installed game.
- Classic 30 adds roster verification and opt-in private replay recording. The same build passed nine CTest targets, 118 Python tests, import verification of 770 powers across 35 fighters and 25 separate live probes. Four roster openings exercised all four settings. The Right selection is a draw. Check the guest roster masks and loaded models, never a previous fighter ID.
- Four linked Jun runs on Easy earned three keys and cleared Underground. The 17 clears took six retries. The final run ended at 140,490 points and 85 HP. The separate Normal Backstreets clear had 17,490 points and 62 HP. All 1,416 campaign damage events passed an independent check. No new enemy start or incoming hit occurred during 8,782 protected ticks. The private video set has ten annotated clips and a combined silent reel with chapter markers.

## Remaining differences

Repeat both Darkness encounters and the Fortress pairs. The ordinary Fortress pair still fails to cross on the moving sample, and both higher ranks crowd the player. Improve later recovery and threat distance without changing the explicit damage and wake checks. Measure real player inputs and more end-to-end fighter and difficulty combinations. Camera projection does not rule out a body blocking the view. The game uses native substitutes and original procedural effects.

Keep footage, profiles, builds, original assets and data private. Preserve earlier handover ZIPs, include a documentation-only handover in each commit and check the private recovery archive. Keep this branch separate unless authorized to integrate it.
