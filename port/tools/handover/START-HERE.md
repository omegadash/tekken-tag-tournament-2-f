# Tekken Force M13.3 · Pause menu

## Resume

Use tekken-force-m13-pause based on M13.2 at 690754d. Check Git status first. Read BUILDING.md and port/tools/tekken_force_roadmap.md. Preserve the tested Grip14, M13.1, M13.2 and M13.3 builds and profiles. Build each new checkpoint separately. Do not push or merge without explicit authorization.

Include an updated documentation-only ZIP under port/tools/handover and verify a separate private recovery archive for each commit. A fresh checkout needs its own local hook. Keep assets, captures, profiles, builds, logs, local paths and private history out of the public handover.

## Controls

Start pauses Force. Use up or down on the D-pad or left stick and A to choose. Release between presses. B or Start resumes. In the difficulty picker, B cancels to the pause menu. Start resumes without applying a change.

- Retry Run restarts Tulip at full health and zero points with the current fighter and difficulty. From stage two it reloads the roster through the native arena transfer.
- Retry Stage restarts wave one at full health with the current arena, roster, entry score and difficulty.
- Character Select returns to the fighter grid for a fresh run and difficulty selection.
- Change Difficulty opens the existing picker at the current setting. Confirm to resume in place. New decisions use the updated timing. Existing attacks keep their committed timing.
- Exit returns to the main menu.

## Tests

Both host suites passed. The camera suite covers navigation, held input, picker cancellation and confirmation, resume, HUD cache changes, full-run restart and stage checkpoint restoration.

For replay validation enable TTT2_TF_DIAG=1 and TTT2_TF_SELDIAG=1. From the repository root run python port/tools/check_force_pause.py LOG for the first sequence and append --campaign for the second.

1. Miguel on Tulip, Normal. Change to Hard, retry the stage, retry the run, resume with B and Start separately, choose Character Select, select Jun on Normal and Exit. Verify the fighter grid and main menu visually. The checker confirms 11 events and rejects the early failed resume replay.
2. Jun on Easy cleared 13 Combots and the boss on Tulip with 116 HP. Stage two opened with 146 HP and 4,600 points. Retry Stage restored 180 HP at 4,600 points on stage two. Retry Run returned to Tulip wave one with 180 HP and zero points. Both retained Jun and Easy. The campaign checker confirmed all five events.

## Remaining checks

Repeat with a physical pad, including rapid inputs just as the pause screen opens. Check stock Practice and Arcade separately. The current automated checks use scripted controller input. Retain earlier manual audio, balance and Grip14 regression checks. The next planned work is M14 encounter pressure. Review the roadmap before changing combat.
