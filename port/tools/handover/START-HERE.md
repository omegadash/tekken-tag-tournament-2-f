# Tekken Force M14.2 · Rear entries, flanks and replacements

## Resume

Use tekken-force-m14-encounters, based on M14.1 at 500f35c. Check Git status before editing. Read BUILDING.md and port/tools/tekken_force_roadmap.md. Keep the tested builds and profiles intact. Use a separate build directory. Include a fresh documentation ZIP and verify the private recovery archive for every commit. Keep logs, game data, builds, profiles, captures and private history local. Do not push or merge without authorization.

## Encounters

Both arenas use the same middle waves. Rear means behind rightward GO travel even if the player turns around. Depth is measured from the stage centre in millimetres.

| Wave | Entry | KOs | Stage points so far |
|---|---|---:|---:|
| 1 | Tulip left lead then right partner at +72 ticks. Both start together in arena 15. | 2 | 200 |
| 2 | Two from the right, then one from the left at +90 ticks. | 3 | 800 |
| 3 | Opposing flanks at depths -800 and +800. The centre runner starts 1,700 mm farther right. One replacement. | 4 | 2,000 |
| 4 | Two from the rear at depths +700 and -700, one from the front. One replacement. | 4 | 3,600 |
| 5 | Solo boss in slot 1. | 1 | 4,600 |

Stage::Tick starts the replacement countdown when the first KO removal finishes. After 42 simulation ticks the same slot returns with a fresh generation from the opposite side of its original entry. Stage::EntryFor selects the lane. Waiting slots cannot attack or be selected. GO waits for all entries and removals. The cap stays at three live opponents and a single attack owner.

## Verification

Both host suites passed. Tests cover each replacement slot in each layout, simultaneous removals, stale KO flags, loss, reset, gate timing and the full scoring route.

A single Easy replay with fighter 42 cleared both arenas at 9,200 points and 113 HP. Loading and encounter checks passed. Each arena paid for 13 Combots and a solo boss. Both rear arrivals took 90 ticks. All four replacements reused slot 3 after 42 ticks and came from the left. Slots 0 and 2 were tested as replacements in host tests only. All 13 strike or follow-up samples belonged to one attack owner per tick. Both projected torsos were in frame for all nine HP drops. No knockdowns occurred, leaving wake-up pressure unverified.

For a continuous replay, enable TTT2_TF_DIAG=1 and TTT2_TF_SELDIAG=1. Set TTT2_TF_GAMEPLAY_TRACE to a fresh private file. Select Easy and clear both arenas without retries. From the repository root run the following commands with the private paths substituted.

```
python port/tools/check_force_loading.py LOG --transfer --difficulty easy
python port/tools/check_force_encounters.py TRACE
```

The checker uses the latest strike command and projected torso positions to flag possible unseen damage. It cannot establish exact contact or occlusion. See M14-Tulip-Pair.zip for the earlier Normal opening and retry procedure.

## Remaining M14 work

Repeat under pressure on Normal and higher difficulties. Measure wake-up windows, support approach and handoffs with other fighters. Check a clean miss, depth dodge and eligible multi-target exchange. Review gauge order and camera framing by eye. Keep concurrent attacks disabled. Retain earlier manual checks from the M13 handovers.
