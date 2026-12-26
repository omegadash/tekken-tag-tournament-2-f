# Classic 7 soldier pressure and standing guard

[How to play](CLASSIC-FORCE.md) · [Build and test record](VERIFICATION.md) · [Classic 6 comparison](CLASSIC-6.md)

Across nine matched windows, the average absolute difference from Expanded in remaining player health fell from **21.8 to 8.3 HP**. The difference in longest attack pause fell from 24.8 to 20.0 ticks. Some handoffs were further from the reference, especially in the regular Darkness opening. The tables below use one observation per version and encounter, with each encounter weighted equally in these averages.

## What changed

- A locked walk into a standing soldier now slows at a separation of 1,024 floor units. Only the closing portion of that walk is limited. The player can retreat, attack or use free movement. On alternate walk frames, continued forward pressure at that boundary advances the nearby soldier's existing decision timer at its contact rate.
- Clean right kicks and crouching punches discard small reversed animation steps observed in the native reactions. A completed eight-step mid or right-kick impulse holds the accepted floor position for the rest of the matching standing stagger, up to frame 38. A new move, life change, interrupted impulse or return to walking ends the correction. A right kick that connects on a diagonal can link along the measured direction of recoil.
- In the later Fortress pairs the second soldier takes the outside lane during the lead's retreating kick. It can turn into an opening strike from the flank and tries to stay opposite the lead after knockback. A waiting partner closes another half step as a long jab string ends. The timer, direction and turn checks still govern each command.
- The off-target decision uses a permutation of the same 4,096 possible rolls. This avoids a cluster of early failures and preserves the number of qualifying outcomes at each threshold. The move choices and the pressure rules remain approximations of Expanded's CPU decisions.
- Against neutral input, the Darkness opener can use two crouching punches into a mid. The Fortress partner can finish its low kick and yield the turn. Some standing attacks give the defender more space during startup. The native game decides whether a blow connects and whether the defender blocks it.
- A soldier can catch its partner with a live attack. The extra collision check requires a nearby upright soldier crossing the attack line and a validated active motion. The usual hit shapes and damage calculation apply. An intercepted hit can remove a soldier without scoring points for the player. The native forward wake-up roll no longer does automatic damage against soldiers when no attack button is held.

## What the comparisons measure

These are Normal Xiaoyu observations against local Tekken 3 Expanded 1.6.0 recordings from the same US game version. Seven hold Right and two leave the controls neutral. The rank probes start at later pairs in isolated QA profiles. Each row begins at the first playable sample with a live lead. It ends at the earliest player KO, the end of the shared lead encounter or 1,100 ticks. Counts include the player KO contact. All three samples have the same opening health and horizontal input within each window.

Read each cell as **Expanded / Classic 6 / Classic 7**. A dash means the event or pair was absent. Commands are attack button edges, including unconfirmed starts. Quiet counts the longest stretch without an attack command, including the opening and the end. A handoff means a change in the slot issuing the next attack. Range is the median player-to-attacker distance when a command starts.

| Encounter | Ticks | Commands | Quiet | Handoffs | Hits | Guards | HP left | First partner input | Range |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Backstreets | 1100 | 9 / 9 / 9 | 157 / 135 / 135 | 0 / 0 / 0 | 5 / 7 / 7 | 0 / 0 / 0 | 58 / 38 / 40 | - / - / - | 1087 / 713 / 1009 |
| Badlands | 400 | 5 / 5 / 5 | 108 / 115 / 118 | 1 / 1 / 1 | 4 / 4 / 5 | 0 / 0 / 0 | 70 / 87 / 67 | 356 / 383 / 382 | 1021 / 719 / 1024 |
| Darkness | 750 | 11 / 9 / 11 | 102 / 123 / 111 | 2 / 3 / 4 | 8 / 7 / 7 | 0 / 0 / 0 | 0 / 31 / 5 | 240 / 252 / 283 | 1264 / 1083 / 1080 |
| Fortress | 518 | 13 / 10 / 11 | 60 / 116 / 71 | 2 / 1 / 1 | 10 / 7 / 9 | 0 / 1 / 0 | 0 / 37 / 6 | 212 / 213 / 224 | 1571 / 1356 / 1131 |
| Darkness rank 3 | 762 | 12 / 9 / 10 | 116 / 129 / 101 | 3 / 2 / 5 | 9 / 7 / 9 | 1 / 0 / 0 | 4 / 10 / 0 | 314 / 309 / 302 | 1363 / 987 / 1035 |
| Fortress rank 2 | 758 | 14 / 11 / 10 | 121 / 115 / 159 | 3 / 5 / 3 | 7 / 9 / 8 | 0 / 0 / 1 | 23 / 0 / 8 | 120 / 135 / 128 | 1333 / 1093 / 1071 |
| Fortress rank 3 | 839 | 14 / 12 / 13 | 100 / 131 / 95 | 7 / 7 / 4 | 10 / 10 / 8 | 1 / 0 / 3 | 17 / 0 / 41 | 122 / 135 / 121 | 1410 / 1382 / 1113 |
| Darkness idle | 1100 | 16 / 13 / 11 | 136 / 148 / 156 | 0 / 0 / 0 | 0 / 0 / 0 | 12 / 10 / 9 | 130 / 130 / 130 | - / - / - | 1297 / 1147 / 986 |
| Fortress idle | 1100 | 18 / 17 / 15 | 178 / 123 / 128 | 4 / 5 / 4 | 1 / 4 / 1 | 13 / 11 / 13 | 118 / 73 / 118 | 164 / 191 / 170 | 1241 / 1007 / 1140 |

## Positions between attacks

The distance columns use gameplay roots in floor units. A model can lean away from its root during an animation. The first three measurements use the shared ticks when the player and lead are alive. Depth is the absolute distance across the lane. Close counts lead ticks below 900 units. The next three use only ticks with both soldiers alive in every run. Opposite counts ticks when the player is between them along the stage. Both near counts ticks with both soldiers inside 1,536 units. The final columns count observed soldier health losses and KOs over the comparison window, including losses outside the shared pair ticks. A health loss alone does not identify its source.

| Encounter | Lead ticks | Median gap | Median depth | Close | Pair ticks | Opposite | Median soldier gap | Both near | HP drops | KOs |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Backstreets | 1100 | 1156 / 719 / 1009 | 85 / 16 / 13 | 33 / 722 / 162 | 0 | - / - / - | - / - / - | - / - / - | 0 / 0 / 0 | 0 / 0 / 0 |
| Badlands | 399 | 1257 / 729 / 910 | 148 / 88 / 56 | 34 / 240 / 77 | 359 | 0 / 68 / 0 | 958 / 1937 / 1232 | 56 / 45 / 34 | 0 / 0 / 1 | 0 / 0 / 1 |
| Darkness | 749 | 1285 / 1213 / 1024 | 737 / 612 / 342 | 81 / 289 / 296 | 531 | 0 / 0 / 0 | 1274 / 1119 / 1123 | 102 / 320 / 277 | 2 / 0 / 0 | 1 / 0 / 0 |
| Fortress | 517 | 1521 / 1658 / 2016 | 577 / 249 / 237 | 51 / 129 / 69 | 512 | 182 / 0 / 0 | 1739 / 1004 / 1285 | 83 / 140 / 63 | 0 / 2 / 0 | 0 / 0 / 0 |
| Darkness rank 3 | 761 | 1499 / 1073 / 1371 | 591 / 256 / 590 | 128 / 317 / 143 | 761 | 179 / 0 / 0 | 1946 / 1102 / 1382 | 224 / 158 / 306 | 0 / 2 / 0 | 0 / 0 / 0 |
| Fortress rank 2 | 757 | 1686 / 1447 / 1683 | 315 / 584 / 781 | 5 / 166 / 18 | 757 | 366 / 0 / 74 | 2260 / 1129 / 1189 | 52 / 382 / 241 | 1 / 1 / 0 | 0 / 0 / 0 |
| Fortress rank 3 | 838 | 1464 / 1657 / 1344 | 712 / 669 / 707 | 103 / 34 / 99 | 838 | 655 / 0 / 394 | 2063 / 1100 / 1757 | 201 / 352 / 291 | 1 / 1 / 0 | 0 / 0 / 0 |
| Darkness idle | 1100 | 1324 / 1147 / 1052 | 860 / 558 / 617 | 98 / 409 / 395 | 0 | - / - / - | - / - / - | - / - / - | 0 / 0 / 0 | 0 / 0 / 0 |
| Fortress idle | 1100 | 1321 / 835 / 1148 | 694 / 530 / 552 | 133 / 596 / 266 | 807 | 0 / 0 / 0 | 940 / 1100 / 1037 | 352 / 90 / 165 | 4 / 0 / 0 | 3 / 0 / 0 |

## Reading the results

- **Backstreets.** The first four decisions came at 97, 211, 345 and 479. Expanded used 97, 208, 354 and 488. The retreating kick missed in both runs. The lead still attacked early later on and landed two extra blows.
- **Badlands.** The partner's kick at tick 399 hit both the lead and Xiaoyu. It knocked out the lead and gave the player no points. That ends this shared window at 400 ticks. Comparing the remaining encounter as if the first soldier were still present would mix different opponents.
- **Darkness.** The first partner input in the regular opening was 43 ticks late. The rank-three lead did better. Its mid, right kick, repeated right kick and crouching punch started on 88, 135, 183 and 231. Contacts arrived on 103, 151, 199 and 245 in both games. The first right kick took 19 HP against 14 in Expanded. The partner attacked 12 ticks early, then the sequences diverged.
- **Fortress.** With Right held, the first five lead commands were within one tick of Expanded. The partner used the same mid, kick, jab and kick, twelve ticks late. Classic 6 was one tick late here. In the earlier Classic 7 test the partner paused during the approach and fell 39 ticks behind. The final change recovered 27 of those ticks.
- **Later pairs.** The rank-three Fortress partner started one tick early. The pair occupied opposite sides for 394 of 838 ticks, compared with zero in Classic 6 and 655 in Expanded. Rank two still spent only 74 of 757 ticks on opposite sides. Its median lead distance was within three units of Expanded, though the depth gap was much larger.
- **Standing guard.** Both Darkness runs retained full life. The first three moves now match, starting four, four and eight ticks early. Classic 7 recorded nine blocks against twelve in Expanded. In Fortress the first partner input was six ticks late. Both games recorded one hit, 13 blocks, four handoffs and 118 HP. Expanded's lead knocked out three partners in this window. No partner fell in the port's guard recording.

These are single observations with matched input. A similar HP total can hide different choices, contacts or spacing. The logs measure game state and do not establish identical animations or identical behavior with the full roster.

## Repeat the comparison

Use a separate QA profile for each test. Supply the corresponding private Expanded capture folder and the QA output directories printed by the two builds.

```powershell
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Sustained -Chapter 3 -ObserveInput NEUTRAL -TimeoutSec 240
python -B QA/Compare.py --chapter 3 --ticks 1100 --spacing --pressure $expandedFolder $classic6Folder $classic7Folder
```

Omit `-ObserveInput NEUTRAL` for the Right runs. Chapters 0 through 3 are Backstreets through Fortress. For the late pairs add `-RankPair 3` in Darkness or `-RankPair 2` or `-RankPair 3` in Fortress. The `--spacing` report also prints the sustained comparison. Check for matching initial health and zero input mismatches. Compare fresh captures over their own common prefix because native starts and collision timing can vary between runs.
