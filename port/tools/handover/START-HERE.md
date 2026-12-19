# Tekken Force M13.1 · Loading

## Resume

PR #8 merged into main at 9ba01e5. Grip14 remains the M12 baseline. Use the separate tekken-force-m13-loading branch. Check Git status first. Keep builds, profiles, captures, logs, assets and local history private. Do not publish or merge without the owner's direction.

Read BUILDING.md and port/tools/tekken_force_roadmap.md. Build the port with its existing dependencies in a separate build directory. Keep the M12 executable and test profile intact. Every commit needs a fresh documentation ZIP under port/tools/handover and a verified private per-commit archive. Check the local hook before committing in a new checkout.

## Implementation

Force keeps the player's normal confirmation. The native model lookup and slot writer supply the Combots and boss without CPU grid navigation, TAG selection for the CPU or extra fighter confirmations. The stage is committed without its confirmation cue. The audio mixer remains unchanged. The loading panel shows the destination stage and entry score with an animated light. It clears on the gameplay camera path. Existing diagnostic switches still apply.

## Tests

- Both host suites passed, including the loading artwork and entry-score checks.
- Miguel entered Tulip with two active enemies, full life and zero score. The X+A replay recorded a 35 HP drop and a full-life restart. Window captures show Stage 1 / 2 and gameplay.
- Jun cleared 13 Combots and the boss on Tulip. Stage 2 / 2 displayed 4,600 points. Arena 15 opened with Jun, two active enemies, 4,600 points and 162/180 HP after the 132 HP finish.
- Run python port/tools/check_force_loading.py LOG with TTT2_TF_SELDIAG=1 and TTT2_TF_DIAG=1. Add --transfer for a continuous run through the second opening. The checker rejected the old Grip14 CPU picker and accepted the new first-stage logs.

## Open checks and next step

Listen for the player's confirmation and any residual menu audio on hardware. Check manual cancel, timeout recovery, stock Practice and Arcade. Preserve the outstanding Grip14 controller checks in Grip14.zip. The replay checker measures state and does not verify sound.

M13.2 adds Easy, Normal, Hard and Very Hard with Normal preserving Grip14 timing. M13.3 replaces Practice options in Force. Encounter pressure moves to M14. See the roadmap for acceptance tests.
