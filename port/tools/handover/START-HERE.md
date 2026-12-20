# Tekken Force M14.9 · Grounded recovery and secondary contact

## Resume

Use tekken-force-m149-investigation based on M14.8 at 348de24. Check branch and Git status first. Read BUILDING.md and port/tools/tekken_force_roadmap.md. M14.5 remains the playable build. This investigation changes replay tooling and documentation only. Keep concurrent attacks disabled and preserve all builds and profiles. Include a documentation ZIP and verify the private recovery archive for every commit. Keep diagnostic builds, captures, logs, profiles, assets and private history local. Do not push or merge without authorization.

## Feng Wei

The long wait followed the input script. In M14.8 run 4 the jump routine checked for posture 12, while Jun entered posture 13 after a knockdown. The script sent no get-up command until the jump test timed out and normal movement resumed. The grounded animation cycled for 2,301 ticks at 81 HP. Right appeared on the axes at 13966 and get-up began six ticks later. Jun could walk at 14065. Protection stayed active throughout the grounded interval. Posture 14 had already set the wake guard. Posture 13 alone does not set it in WakeProtection::Sample.

| Very Hard Jun vs Feng | Posture 13 start | Duration | First axis or kick input | Exit | Walk |
|---|---:|---:|---|---:|---:|
| M14.8 run 4 | 11671 | 2301 | Right 13966 | 13972 | 14065 |
| Trial 1 | 2554 | 6 | Up held 2554 | 2560 | 2631 |
| Trial 5 | 1932 | 58 | A queued 1978 | 1990 | 2052 |
| Trial 6 | 1430 | 253 | Right 1677 | 1683 | 1738 |

Trial 5 went directly into a wake-up kick. Native contact at 2008 took Feng from 287 to 274 HP. Jun kept 167 HP. Trial 6 deliberately waited 240 ticks before queuing Right and retained 119 HP. Button queue time is from the scripted input transcript. Axis time is from the game. No automatic recovery timeout was established. Handle both 12 and 13 in future wake-up scripts. Keep their metrics separate.

## Jun A+B

M14.8 run 1 recorded slot 2 at 2,051.8 mm on ticks 5048 and 5054. Both native queries missed that opponent. The side-view fallback accepted both and HP fell by 6 then 28. The selected red opponent also took both hits. The original trace contains positions and damage but lacks the exact collision geometry. The two surrounding captures cannot establish exact limb contact.

In trial 2 the same attack reached a secondary opponent through the native query alone at 2,041.9 and 2,041.2 mm on frames 20 and 26. It dealt 6 then 28 HP. Another native pair at 2,235.1 mm gave identical damage. The furthest attack endpoints measured about 1,909 and 2,145 mm horizontally on the first pair. The defender’s pose and collision volumes also affect contact.

The fallback in sub_822CB9F0 rotates the attack into the camera plane, places the defender at equal radial separation and rotates the hurt pose to oppose the attacker. It restores the coordinates after the query. At tick 1668 the native query missed and the fallback hit slot 0 at 2,953.3 mm for 28 HP on frame 28. The furthest attack endpoint was 2,393.9 mm. Both radial measurements were preserved within 0.2 mm. The change was alignment. Slow captures show the exchange near the screen edge. A projected image cannot prove 3D overlap. This longer hit merits review before tuning. A flat 2 m limit would also reject native hits.

## Reproduce

Enable TTT2_TF_DIAG=1, TTT2_TF_SELDIAG=1 and TTT2_TF_GAMEPLAY_TRACE with a new private file per run. Use Jun on Very Hard. In wave three approach clustered opponents, use A+B and compare each defender's contact path and HP. Against Feng Wei, jump at about 880 mm during approach and release directional input during protected recovery. When posture 13 appears, compare A after 45 ticks with Right after 240 ticks in separate trials.

```
python -B -m unittest discover -s port/tools -p "test_force_*.py"
python port/tools/check_force_recovery_reach.py --run LOG TRACE --run OTHER_LOG OTHER_TRACE
```

The report lists completed posture 13 episodes ending in walking and damaging secondary contacts during posture 26 at least 1,750 mm away with another live target selected. Zero samples mean missing coverage. Use the correct launch log for each trace. Optional diagnostic geometry compares horizontal separation and maximum endpoint radius. The audit checks all fight groups for pressure violations.

Six private diagnostic trials used separate profiles and a separate build with wave selection and a fixed Feng draw. Trial 2 started at wave three and briefly slowed after long side contacts for capture. The other trials started at the boss. Trials 1, 3 and 4 ended in defeat. Trials 3 and 4 yielded no completed posture 13 sample. Trials 5 and 6 stopped after recovery. No pressure violations were flagged. Both host tests and 28 Python tests passed. No diagnostic controls are included in the playable build.

## Next check

Measure native and aligned collision volumes against the visible limb and body at the same tick, especially on secondary targets at oblique angles. Compare separated and clustered targets before deciding whether to narrow the fallback. Keep native hits and single attack ownership intact.
