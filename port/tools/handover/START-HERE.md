# Tekken Force M14.8 · Jun interaction checks

## Resume

Use tekken-force-m148-contact based on M14.7 at 1590d00. Check Git status and branch first. Read BUILDING.md and port/tools/tekken_force_roadmap.md. These are replay checks on the unchanged M14.5 executable. Preserve all tested builds and profiles. Keep one attack owner. Include an updated documentation ZIP and verify the private recovery archive for each commit. Keep assets, saves, builds, captures, traces and private history local. Do not push or merge without authorization.

## Results

Four isolated copies matched the tested M14.5 executable byte for byte. Jun (42) entered through character select on Very Hard with scripted controller inputs. Numbers below refer to game ticks in the named replay. All boss draws were automatic.

Three campaigns finished at 9,200 points. Run 3 was a focused Tulip reversal test. All 23 unit tests passed. The pressure checks found no non-owner commands, automatic running attacks, strikes during protection or suspected offscreen damage, including the losing attempts.

| Run | Tulip boss and clear HP | Arena 15 boss and clear HP | Arena 15 losses |
|---|---|---|---|
| 1 | Miguel, 17 | Kazuya, 18 | None |
| 2 | Heihachi, 6 | Leo, 171 | Wave four and Leo |
| 4 | Feng Wei, 18 | Bruce Irvin, 82 | Wave four |

The checker identified six damaging wake-up kick ticks against bosses, two reversals, two synchronized throws, two depth cancellations, four clear miss windows and 166 multi-victim damage ticks. Counts are samples across all attempts. A string may score on multiple ticks. Run 1 also passed the red removal check with 11 removals in 7–9 ticks.

| Test | Evidence |
|---|---|
| Boss floor and clean miss | In run 1 against Miguel, Jun's A+B reduced 300 to 266 HP. Miguel reached posture 12 at 9712 and recovered. At 10060 he struck at about 625 mm. His new move advanced for 45 frames with no contact logged and no HP change on either side. |
| Wake-up kick | Heihachi put Jun on the floor in run 2 at 12863 and 13340. A during recovery produced native contacts at 12898 and 13369 before walking returned. Heihachi went from 300 to 287 to 274 HP. Jun was protected at both contacts. |
| Reversal | In run 3 use back relative to the attacker plus X+A during windup. Incoming contacts at 1970 and 2292 each led to 5, 7 and 23 damage to the attacker at +28, +60 and +86 with no player loss. Earlier mistimed attempts took hits. |
| Throw | In run 1, X+A contacts at 472 and 1278 each led to 93 synchronized frames and a 35 HP loss for the held enemy. A separate attempt at 938 was interrupted. |
| Depth dodge | In run 2, double taps in opposite depth directions moved the player during windup. At 2555 and 2846 the opponent returned to approach at offsets of −199.53 and +228.63 mm. Neither issued a strike or follow-up and Jun lost no HP in the next 25 ticks. Range also changed. Later steps took hits. |
| Two victims | In run 1 at 5054 the same attack registered a native contact on slot 3 and a side-view contact on slot 2. Both live opponents lost 28 HP on that tick. The side-view query logged 2,051.8 mm versus 1,060.2 mm for the selected enemy. Both were in frame, but the surrounding captures miss the exact contact frame. Review that reach visually before tuning. |
| Delayed get-up | Against Feng Wei in run 4, the script waited for posture 12 and did not send a kick during posture 13. Jun remained protected at 81 HP for 2,301 ticks starting at 11671. A direction at 13958 was followed by get-up at 13972. This sample does not measure unattended recovery time. |

## Repeat and limitations

Set TTT2_TF_DIAG=1, TTT2_TF_SELDIAG=1 and TTT2_TF_GAMEPLAY_TRACE to a fresh private path per replay. Use X+A close to the lead, then back+X+A about 140–210 ms into a windup in a separate trial. Double-tap up or down and hold the second press during approach. Use X and Y to cluster opponents, then A+B. Jump as a boss approaches about 780 mm and tap A repeatedly upon landing. Record the HUD and input times. Use a new log and trace for each run.

```
python -B -m unittest discover -s port/tools -p "test_force_*.py"
python port/tools/check_force_interactions.py --run LOG1 TRACE1 --run LOG2 TRACE2 --run LOG3 TRACE3 --run LOG4 TRACE4
```

The checker combines coverage across matched log and trace pairs. It includes failed attempts in pressure review. It uses move timing, contact pairs, live generations and HP changes. Input labels come from the separate controller transcript. The throw and reversal timings are specific to these Jun moves. The clean miss is a diagnostic window. Framing uses projected torsos, which cannot establish occlusion. A depth cancellation does not prove that depth alone caused the miss.

## Remaining work

Repeat delayed get-up with explicit inputs in both grounded postures. Compare the far side-view contact against separated and clustered targets with a second fighter. Keep concurrent attacks disabled.
