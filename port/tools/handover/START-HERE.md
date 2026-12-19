# Tekken Force M14 · Tulip staggered pair

## Resume

Use tekken-force-m14-tulip, based on M13.3 at 194b405. Check Git status before editing. Read BUILDING.md and port/tools/tekken_force_roadmap.md. Preserve prior tested builds and profiles. Use a separate build directory. Every commit needs an updated documentation ZIP and verified private recovery archive. Keep logs, game data, builds, profiles, captures and private history local. Do not push or merge without authorization.

## Encounter

Tulip wave one opens with slot 0 from the left. Slot 3 enters from the right at depth -650 mm after 72 simulation ticks. The delay starts again on retry. During the wait, slot 3 has no gauge, target eligibility or attack turn. An early KO cannot open the gate before the queued fighter is removed. The pair pays 200 points. Stage two retains simultaneous entry. Later waves, three active slots, replacements, solo boss, rewards, normal attack timing and one attack owner remain unchanged.

Stage::Plan selects an opening mask, delayed mask, delay and KO replacement count. Stage::entries supplies side, depth and extra approach distance. UpdateStage activates only the returned slots. The trace role records entry, support, approach, windup, strike, recovery and disengagement.

## Tests

Both host suites passed. Coverage includes the 72-tick boundary, early KO, stale removal, loss on arrival, retries, subsequent waves and the 9,200-point two-stage host route.

Two Normal Miguel replays and their retries showed slot 3 entering at tick 72 and supporting at tick 164. All four idle lead-to-support handoffs took 24 ticks after recovery. RB selected slot 3 on retry. Both clears paid 200 points and reached wave two with three active enemies. In the pressure test, stepping toward attacks produced six HP drops, plus one more during the retry. Both projected torsos were in frame at each drop. The six completed windows from first walkable sample after damage to the next strike command measured 100 to 154 ticks. No knockdowns occurred, so wake-up pressure remains unverified. Pass --require-damage to the pair checker for this test.

Enable TTT2_TF_DIAG=1, TTT2_TF_SELDIAG=1 and TTT2_TF_GAMEPLAY_TRACE with a fresh private path. Select Miguel on Normal. Wait for several turns, retry the stage, test RB, defeat the pair and advance. Run python port/tools/check_force_loading.py LOG --difficulty normal and python port/tools/check_force_pair.py TRACE from the repository root. Read the tf-turn events for release reasons. Projected torso position estimates framing. The most recent strike identifies a likely attacker. This does not establish exact contact or visual occlusion.

## Remaining M14 work

Continue measuring wake-up and offscreen pressure with other fighters and controller inputs. Check a clean miss, a depth dodge and an eligible multi-target exchange. Rear entries, opposing flanks, replacement variations and full two-arena gameplay acceptance remain open. Keep one attack owner until the fairness checks support changing it. Retain earlier manual checks from the M13 handovers.
