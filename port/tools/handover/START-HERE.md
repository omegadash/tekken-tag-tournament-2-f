# Tekken Force M12 · Grip14

## Resume

Read BUILDING.md and port/tools/tekken_force_roadmap.md in this checkout. The project uses the owner's existing local game data and build dependencies. This handover contains documentation only. The source snapshot is available from the associated PR. Keep game data, local builds, saves, traces and private Git history outside the public repository.

The owner paused M12 at Grip14. Check the status of PR #8 before starting M13. Preserve the current work and include a fresh handover bundle with every commit.

## Verified behaviour

- Both host test suites passed. Scripted stick and D-pad checks used Miguel on Tulip with 50% pullback.
- Across 16 attempts, six throws completed for 35 HP each, nine were interrupted and one missed. Palm contact held in 548 paired samples through frame 59. Release starts on frame 60.
- Three interruption samples showed an estimated 0.30 mm of forearm overlap at the head. This is based on joint volumes. Physical controller checks at both depth limits remain open.
- No backward steps occurred across 1,167 sustained movement samples. All 32 stops held the displayed position.

## Next milestone

M13 focuses on encounter timing and enemy pressure. Begin with one configurable staggered pair. Measure support approach, attack handoff, wake-up time and offscreen hits before trying simultaneous attacks. Preserve three active slots, the solo boss, rewards, checkpoint retry, depth controls and RB targeting. Check the roadmap for acceptance criteria.

## Handover contents

START-NEW-CHAT.txt supplies a prompt for a fresh session. The included roadmap records the milestone plan. Verify the current code and tests before assuming that these results apply to a later build.
