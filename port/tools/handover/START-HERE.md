# Tekken Force M14.14 · Strict secondary overlap

## Resume

Use tekken-force-m1414-strict from M14.13 at 54d42f0. Check branch and Git status first. Read BUILDING.md and port/tools/tekken_force_roadmap.md. Keep concurrent attacks disabled and preserve the existing builds and profiles. Include a new documentation ZIP with each commit and verify its private recovery archive. Keep game assets, builds, logs, captures and saves private. Do not push or merge without authorization.

The new source defaults to strict. The earlier playable builds are unchanged. To compare, set TTT2_TF_SECONDARY_OVERLAP before starting the process. Use off for the previous unrestricted fallback or 10mm for 10 mm of tolerance. Leave it unset for strict. Empty strings and unrecognized values also select strict.

## Borderline review

Both M14.13 cases occurred in arena 15 wave four on Very Hard during alternating X and Y inputs. Nearby screenshots show the encounter but cannot resolve the instant of contact. Reconstructed the collision volumes at the logged ticks from the original attack segments and 14 hurt records. Positive clearance remained after clipping each segment to the height of the hurt volume and ignoring depth.

| Fighter | Tick | Runtime gap | Replay gap | 3D clearance | Defender HP |
|---|---:|---:|---:|---:|---:|
| Kazuya | 30474 | 2.595 mm | 2.598 mm | 698.381 mm | 145 |
| Feng | 22701 | 5.602 mm | 5.601 mm | 5.747 mm | 67 |

The replay uses rounded coordinates and the arena X axis. Its results agree within 0.01 mm. Both gaps were positive. The same live opponents kept their HP from the tick before the query through eight ticks afterward. Kazuya still made native contact with his primary and dealt 16 damage to a different secondary on that tick. Feng narrowly missed behind him. A 10 mm margin would admit both fallback tests. These logs cannot establish whether either would deal damage under that setting.

Keep native hits first. Test the projected gap only on a player fallback against a different solid opponent. Allow touching volumes. Preserve target history on consecutive queries during the same move after a KO. The change only selects the default allowance.

## Verification

Both C++ host tests and all 51 Python tests passed. The M14.12 Jun comparison and M14.13 Kazuya and Feng campaigns passed offline. These full campaigns used the earlier diagnostic executable.

The isolated M14.14 build ran Roger Jr. on Very Hard with the overlap setting unset. Tulip waves 1-3 cleared at 2,000 points and 157 HP. All 102 secondary queries used zero allowance. Strict skipped 92 and allowed 10. Five ticks damaged multiple enemies. The encounter checks flagged no pressure or follow-through issues. This live run stopped after wave three.

Run from the source root with each private log paired to its gameplay trace.

```
python -B port/tools/check_force_borderline.py --kazuya LOG1 TRACE1 --feng LOG2 TRACE2
python -B -m unittest discover -s port/tools -p "test_force_*.py"
```

Next, run a full two-arena playthrough with the new default and manual inputs. Watch for attacks that appear to connect during depth changes. Keep comparison modes available for isolating any disputed contact.
