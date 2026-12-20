# Tekken Force M14.7 · Very Hard campaigns

## Resume

Use tekken-force-m147-very-hard based on M14.6 at 948f327. Check branch and Git status first. Read BUILDING.md and port/tools/tekken_force_roadmap.md. M14.7 adds replay checks and documentation. The playable build remains M14.5. Preserve all tested builds and profiles. Keep concurrent attacks disabled. Include an updated documentation ZIP and verify the private recovery archive for every commit. Keep assets, saves, builds, traces, captures and private history local. Do not push or merge without authorization.

## Very Hard campaigns

Two isolated copies matched the M14.5 executable byte for byte. Each used separate settings, saves and scripted controller input through the normal character and difficulty screens. No wave, boss or health override was used. Both launch logs confirmed level 3 in both arenas, with 14 ticks of windup and 42 of recovery.

Both runs cleared on the first attempt with 4,600 points after Tulip and 9,200 at RUN CLEAR. Each arena contained 13 Combots and a solo boss. All 20 waves passed the roster, timing, replacement, gate and payout checks.

| Fighter | Tulip boss | Clear HP | Arena 15 start HP | Arena 15 boss | Final HP |
|---|---|---:|---:|---|---:|
| Kazuya Mishima (14) | Eddy Gordo (33) | 131 | 161 | Forest Law (47) | 7 |
| JACK-6 (19) | Armor King (30) | 97 | 127 | Roger Jr. (20) | 95 |

Kazuya lost 9, 16, 11, 10, 13 and 20 HP against Forest Law. All six losses had the boss in frame. JACK-6 took no boss damage in either arena. Neither run contained a 40 HP drop or a live automatic running attack. The run guard logged 236 blocked samples for Kazuya and none for JACK-6. These are samples, not separate attacks.

| Fighter | Enemy commands | HP drops | Ticks with a post-entry enemy outside frame | Floor recovery to next strike (ticks) | Red removals |
|---|---:|---:|---:|---|---|
| Kazuya | 42 | 30 | 996 | 99 | 11 in 7–9 ticks |
| JACK-6 | 37 | 20 | 398 | 63, 149 | 11 in 9 ticks |

All confirmed floor recoveries occurred in arena 15 before the boss. Times start when walking becomes available. The check found no early windup, strike during protection, non-owner command, suspected offscreen damage or stalled red KO. The two routes do not establish boss floor recovery or balance across the roster. All 17 replay unit tests passed. The previous Hard Jun replay still passed with late recovery windows of 49 and 48 ticks.

## Repeat

Enable TTT2_TF_DIAG=1, TTT2_TF_SELDIAG=1 and TTT2_TF_GAMEPLAY_TRACE with a fresh private path for each run. Start on Kazuya and JACK-6 in separate runs, select Very Hard and clear both arenas. Keep a different boss draw for each player in each arena. After Tulip, confirm continue. In arena 15 waves three through five, vary jump direction as an enemy approaches 750–790 mm, then tap up on landing. Record the boss names on the HUD and preserve the full logs and traces locally.

```
python -B -m unittest discover -s port/tools -p "test_force_*.py"
python port/tools/check_force_very_hard.py --run LOG1 TRACE1 --run LOG2 TRACE2
python port/tools/check_force_pressure.py TRACE1 --red --wake
python port/tools/check_force_pressure.py TRACE2 --red --wake
```

The paired check verifies fighter and boss variety and Very Hard pacing in the logs. It cross-checks opening and clear health against the traces. Keep each trace paired with its original log. Character IDs come from the log. The trace contains no fighter ID. The shared arena checker inspects pressure across attempts and validates completed waves. The separate red KO check expects an uninterrupted trace. The --wake option requires a confirmed floor-to-walk-to-strike sample. A launch alone does not qualify. Framing uses projected torsos and the last strike command. It cannot establish occlusion or identify a native hitbox.

## Remaining checks

Keep the Hard Jun campaign and the targeted M14.5 wake-up and boss tests as baselines. Exercise wake-up kicks, reversals, throws, clean misses, depth dodges and eligible multi-target contact before reassessing pressure. Keep the single attack owner.
