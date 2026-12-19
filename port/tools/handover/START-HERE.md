# Tekken Force M14.3 · Pressure checks and red Combot removal

## Resume

Use tekken-force-m143-pressure, based on M14.2 at 491aa42. Check branch and Git status before editing. Read BUILDING.md and port/tools/tekken_force_roadmap.md. Preserve tested builds and profiles. Use separate output folders. Include a documentation ZIP and verify the private recovery archive for every commit. Keep captures, traces, builds, profiles, game files and private Git history local. Do not push or merge without authorization.

## Red Combot

The Hard baseline showed the extra actor frozen upright after lethal damage until the KO timed out. The M14.3 guard follows the extra actor's move and animation frame at zero life. It requests a native fall once on idle or after three repeated upright samples. If that fails, it removes the stalled actor after three more repeats. A stalled downed pose has a six-repeat limit. Advancing reactions retain normal cleanup. The guard resets on spawn. Stage removal still handles rewards, pickups and replacement timing. The fallback can remove the model directly without a complete fall.

## Tests

Both host suites passed, including progressing, stuck, downed and reset cases. The single-owner scheduler and difficulty settings are unchanged. Jun faced the Tulip pair using timed jumps, movement into attacks and alternating retreats.

| Trial | Strike commands | HP drops | Confirmed knockdowns | Ticks from walking available to next strike |
|---|---:|---:|---:|---|
| Very Hard movement | 29 | 17 | 0 | — |
| Hard airborne hits | 17 | 10 | 3 | 53, 636, 301 |
| Very Hard airborne hits | 18 | 12 | 5 | 24, 25, 14, 14, 14 |

One Very Hard windup started during recovery. No strike command or damage occurred between confirmed floor contact and regained movement. These are observed windows with player input, including evasion and cancelled attacks. They do not guarantee a minimum safe interval.

A fourth Hard replay cleared waves one and two for 800 points, then tested long retreats and reversals in wave three. The two red actors left on KO ticks 9 and 7. The run added 13 strike commands and 10 HP drops. Two completed launch-only windows measured 114 and 29 ticks. One launch reached the next wave before another strike. Across all four final traces, 77 commands respected single ownership and both projected torsos were in frame at all 49 HP drops. There were 749 ticks with a live opponent outside the frame, only 15 of them after entry. Repeat with longer offscreen separation before generalizing.

## Reproduction

Enable TTT2_TF_DIAG=1, TTT2_TF_SELDIAG=1 and TTT2_TF_GAMEPLAY_TRACE with a fresh private path per launch. Use Hard or Very Hard. Jump as the owner approaches about 750–775 mm, vary forward input and repeat until an airborne hit lands. Tap up after landing, recover and let the next strike occur. Confirm posture 12 on the floor. Posture 25 also occurs in ordinary jumps. For the red test clear the first two waves, then hold RB to release lock, change lanes and retreat across the arena in both directions. Check the model visually during removal. Use separate uninterrupted traces for the two tests.

```
python port/tools/check_force_loading.py LOG --difficulty very-hard
python port/tools/check_force_pressure.py PRESSURE_TRACE --wake
python port/tools/check_force_pressure.py KO_TRACE --red
```

The checker associates damage with the last command within 90 ticks and checks projected torsos at the HP change. It cannot establish exact contact or visual occlusion. See M14.2-Encounters.zip for the complete two-arena route.

## Remaining work

Keep concurrent attacks disabled. Repeat wake-up checks in later waves and against bosses with more fighters. Review the early windup and the shortest Very Hard windows with a controller. Check a clean miss, depth dodge and eligible multi-target exchange. Retain earlier manual gauge and framing checks.
