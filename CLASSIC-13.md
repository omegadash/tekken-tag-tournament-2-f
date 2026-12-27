# Classic 8 through 13

[Play instructions](CLASSIC-FORCE.md) · [Verification](VERIFICATION.md) · [Classic 7](CLASSIC-7.md)

The later Fortress pairs made the clearest gains. At rank three they held opposite sides of the player for **680 of 948 shared ticks**, up from 471. Expanded recorded 686. Across seven fights with two active soldiers, the sum of the absolute differences from Expanded in time spent on opposite sides fell from 917 to 525 ticks. The equivalent difference for both soldiers crowding the player fell from 777 to 435 ticks.

Results were mixed for combat balance. Over 7,486 shared ticks, the nine encounters averaged 8.6 HP away from Expanded at the end of each window, against 8.1 for Classic 7. Mean absolute differences in block counts dropped from 0.78 to 0.44. The average difference in the longest attack pause grew from 20.0 to 20.6 ticks. Each window has equal weight in the averages. These are single observations per build, and repeating the inputs can give different results.

## What changed

**Classic 8 · Soldier positioning.** The later Fortress partner can finish the run around the player when neither soldier owns the next move. The rank-two lead leaves space while the longer attack delay runs down. The lead stops giving ground as the next attack window approaches. Applying that rule to rank three pulled the lock onto the partner during a string, so rank three keeps pressing. The opening wait still uses the difficulty table with one random draw per attack. A neutral guard can see the initial low from the Fortress partner, then a standing kick on a close re-entry.

**Classic 9 · Recovery and contact.** The lead's guarded left kick can link at +50 instead of +44. Two clean kicks that launch the player have a longer protected rise. On the recorded uninterrupted get-up, two shapes at +71 and the return of walking at +91 used to open a fresh attack window early. The CPU now waits through +95. Input stays live. A change in fighter, health or recovery motion cancels the extension. The original aerial follow-up in one Darkness recording reaches the player before landing. The native version arrives later and can miss.

The right kick can resolve against a different body region in TU3. The mapping now accounts for that on verified clean hits, including the repeated kick and crouching punch in the late Darkness string. It leaves collision, guard and live hurt volumes with TU3. A matching damage calculation cannot guarantee a matching hit.

**Classic 10 · Gate bosses and Underground.** Three identified gate starters begin without an extra anticipation delay. The Fortress opening palm advances 636 floor units across its twelve startup ticks, following the recorded displacement. An established Fortress boss blocked for ten approach attempts can turn into a close strike after checking range and facing again. Clean opening palms and the Badlands kick use the observed damage region for the identified moves. The Doctor can follow a landed dive with the advancing crouching probe, leaving room for the defender.

**Classic 11 · Player control.** A tap while locked takes a curved nine-tick step with different Up and Down strides. The arc follows the original target while it stays ahead. A target change or crossing keeps the last safe direction. Holding Down starts a crouch after the tap window and releases without arming another tap. Four recorded step paths ended within two floor units of the offline calculation. That figure measures the calculation against stored target paths, without live opponent movement or collision.

**Classic 12 · Fight display.** The importer reads the four rank labels from the checked local executable. The HUD shows the rank, stripe count and KO time bonus above each active soldier's life bar. A key ring shows campaign progress. The rank strips share a cached texture so changing the target does not redraw the artwork. Rerun the importer before compiling with older headers.

**Classic 13 · Campaign testing.** The campaign verifier checks each executable copy, compares the saved settings with the next run's entry settings byte for byte and checks the reward on every clear. The camera report counts projected pairs, including the attacker at a strike start. It flags close foreground alignments for visual review. Projection alone cannot tell whether a body hides another one.

## What the comparisons measure

These are Normal Xiaoyu observations against local Tekken 3 Expanded 1.6.0 recordings from the same US game version. Seven hold Right and two leave the controls neutral. The rank probes start at later pairs in isolated QA profiles. Each row begins at the first playable sample with a live lead. It ends at the earliest player KO, the end of the shared lead encounter or 1,100 ticks. Counts include the player KO contact. All three samples have the same opening health and horizontal input within each window.

Read each cell as **Expanded / Classic 7 / Classic 13**. A dash means the event or pair was absent. Commands are attack button edges, including unconfirmed starts. Quiet counts the longest stretch without an attack command, including the opening and the end. A handoff means a change in the slot issuing the next attack. Range is the median player-to-attacker distance when a command starts.

| Encounter | Ticks | Commands | Quiet | Handoffs | Hits | Guards | HP left | First partner input | Range |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Backstreets | 1100 | 9 / 9 / 9 | 157 / 135 / 135 | 0 / 0 / 0 | 5 / 7 / 7 | 0 / 0 / 0 | 58 / 40 / 40 | - / - / - | 1087 / 1009 / 1009 |
| Badlands | 400 | 5 / 5 / 5 | 108 / 118 / 118 | 1 / 1 / 1 | 4 / 5 / 4 | 0 / 0 / 0 | 70 / 67 / 83 | 356 / 382 / 383 | 1021 / 1024 / 1024 |
| Darkness | 750 | 11 / 11 / 8 | 102 / 111 / 118 | 2 / 4 / 4 | 8 / 7 / 7 | 0 / 0 / 0 | 0 / 5 / 2 | 240 / 283 / 311 | 1264 / 1080 / 1043 |
| Fortress | 518 | 13 / 11 / 11 | 60 / 71 / 71 | 2 / 1 / 1 | 10 / 9 / 9 | 0 / 0 / 0 | 0 / 6 / 6 | 212 / 224 / 224 | 1571 / 1131 / 1131 |
| Fortress idle | 1100 | 18 / 15 / 14 | 178 / 128 / 266 | 4 / 4 / 5 | 1 / 1 / 1 | 13 / 13 / 13 | 118 / 118 / 118 | 164 / 170 / 169 | 1241 / 1140 / 1083 |
| Darkness rank 3 | 762 | 12 / 10 / 9 | 116 / 101 / 126 | 3 / 5 / 4 | 9 / 9 / 8 | 1 / 0 / 0 | 4 / 0 / 14 | 314 / 302 / 302 | 1363 / 1035 / 1058 |
| Darkness idle | 1100 | 16 / 11 / 11 | 136 / 156 / 156 | 0 / 0 / 0 | 0 / 0 / 0 | 12 / 9 / 9 | 130 / 130 / 130 | - / - / - | 1297 / 986 / 986 |
| Fortress rank 2 | 807 | 14 / 11 / 10 | 121 / 159 / 128 | 3 / 4 / 4 | 7 / 9 / 8 | 0 / 1 / 0 | 23 / 0 / 12 | 120 / 128 / 123 | 1333 / 1080 / 1170 |
| Fortress rank 3 | 949 | 16 / 15 / 14 | 100 / 95 / 101 | 7 / 4 / 6 | 10 / 9 / 11 | 1 / 3 / 1 | 17 / 31 / 0 | 122 / 121 / 122 | 1408 / 1047 / 1024 |

## Positions between attacks

The distance columns use gameplay roots in floor units. A model can lean away from its root during an animation. The first three measurements use the shared ticks when the player and lead are alive. Depth is the absolute distance across the lane. Close counts lead ticks below 900 units. The next three use only ticks with both soldiers alive in every run. Opposite counts ticks when the player is between them along the stage. Both near counts ticks with both soldiers inside 1,536 units. The final columns count observed soldier health losses and KOs over the comparison window, including losses outside the shared pair ticks. A health loss alone does not identify its source.

| Encounter | Lead ticks | Median gap | Median depth | Close | Pair ticks | Opposite | Median soldier gap | Both near | HP drops | KOs |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Backstreets | 1100 | 1156 / 1009 / 1009 | 85 / 13 / 13 | 33 / 162 / 162 | 0 | - / - / - | - / - / - | - / - / - | 0 / 0 / 0 | 0 / 0 / 0 |
| Badlands | 399 | 1257 / 910 / 910 | 148 / 56 / 56 | 34 / 77 / 76 | 359 | 0 / 0 / 0 | 958 / 1232 / 1232 | 56 / 34 / 33 | 0 / 1 / 0 | 0 / 1 / 0 |
| Darkness | 749 | 1285 / 1024 / 1520 | 737 / 342 / 730 | 81 / 296 / 74 | 531 | 0 / 0 / 0 | 1274 / 1123 / 1191 | 102 / 277 / 92 | 2 / 0 / 0 | 1 / 0 / 0 |
| Fortress | 517 | 1521 / 2016 / 2016 | 577 / 237 / 237 | 51 / 69 / 69 | 512 | 182 / 0 / 0 | 1739 / 1285 / 1285 | 83 / 63 / 63 | 0 / 0 / 0 | 0 / 0 / 0 |
| Fortress idle | 1100 | 1321 / 1148 / 1358 | 694 / 552 / 861 | 133 / 266 / 161 | 807 | 0 / 0 / 0 | 940 / 1037 / 1127 | 352 / 165 / 458 | 4 / 0 / 0 | 3 / 0 / 0 |
| Darkness rank 3 | 761 | 1499 / 1371 / 1475 | 591 / 590 / 486 | 128 / 143 / 137 | 761 | 179 / 0 / 0 | 1946 / 1382 / 1169 | 224 / 306 / 253 | 0 / 0 / 0 | 0 / 0 / 0 |
| Darkness idle | 1100 | 1324 / 1052 / 1052 | 860 / 617 / 617 | 98 / 395 / 395 | 0 | - / - / - | - / - / - | - / - / - | 0 / 0 / 0 | 0 / 0 / 0 |
| Fortress rank 2 | 806 | 1689 / 1664 / 1662 | 304 / 805 / 485 | 8 / 18 / 111 | 806 | 415 / 74 / 257 | 2279 / 1165 / 1941 | 56 / 277 / 109 | 1 / 1 / 1 | 0 / 0 / 0 |
| Fortress rank 3 | 948 | 1454 / 1298 / 1149 | 684 / 678 / 477 | 105 / 156 / 292 | 948 | 686 / 471 / 680 | 2012 / 1727 / 1863 | 268 / 338 / 462 | 1 / 0 / 0 | 0 / 0 / 0 |

## Reading the results

- **Darkness.** At rank three the first four commands began at ticks 88, 135, 183 and 231 in both games. The hits at 103, 151, 199 and 245 dealt 14, 14, 14 and 9. The partner came in at 302 against 314. In the ordinary opening, both soldiers crowded the player for 92 ticks against 102 in Expanded and 277 in Classic 7. The partner was late by 71 ticks.
- **Fortress.** The rank-two partner's first input came three ticks late. Its median distance from the lead rose from 1,165 to 1,941 units, against 2,279 in Expanded. The rank-three partner opened at tick 122 in both games and the player blocked one attack in both. The native pair still spent 462 ticks very close to the player and delivered a KO while the reference had 17 HP left.
- **Standing guard.** Both Fortress replays against a neutral defender recorded one low hit, 13 guards and 118 HP left. The timing was different. The Classic 13 longest pause lasted 266 ticks, and none of the three partner KOs in the reference occurred. Darkness finished at full health with nine blocks against twelve.
- **Other stages.** Backstreets had two more damaging contacts than the reference. In Badlands, the shared window ends when the earlier build loses its lead soldier. The revised run had the reference's four hits but more life left.

The full nine Classic 13 captures cover 9,299 ticks including time outside the matched windows. They contained 106 direct soldier starts, including three previously committed follow-throughs, with no command issued outside its attack turn. No incoming contact or new strike occurred during 1,060 protected ticks. The damage check matched all 92 contacts with the player and three contacts between soldiers. The player never attacked during these observations.

## Boss openings

The gate table uses **Expanded / Classic 6 / Classic 13**. Classic 6 has matched gate recordings. Each row is 500 consecutive Right ticks with Xiaoyu at Normal. A command and the first loss of life can occur at different times. The last column is the player's remaining health.

| Encounter | First input tick | First HP loss tick | First damage | HP left |
| --- | ---: | ---: | ---: | ---: |
| Backstreets | 97 / 103 / 101 | 107 / 113 / 111 | 15 / 15 / 15 | 60 / 100 / 94 |
| Badlands | 81 / 84 / 82 | 101 / 104 / 102 | 31 / 45 / 31 | 41 / 58 / 72 |
| Darkness | 79 / 84 / 82 | 126 / 94 / 92 | 5 / 5 / 6 | 101 / 85 / 99 |
| Fortress | 38 / 51 / 37 | 50 / 63 / 49 | 19 / 28 / 19 | 39 / 102 / 55 |
| Doctor | 0 / 1 / 1 | 83 / 83 / 83 | 25 / 25 / 25 | 75 / 55 / 74 |

The Fortress opening moved from thirteen ticks late to one tick early and now deals the reference's 19 damage. The Doctor landed a 25-damage dive at tick 83 in all three samples. The new run then had one 31-damage hit at 429. Expanded recorded two small hits at 173 and 352 and another dive at 415. Thus the one-point HP difference hides a different sequence.

Backstreets and Badlands still leave the defender with considerably more health. The first Badlands kick now deals 31, but Expanded landed a second one. In Darkness a setup at 105 did no damage until 126 in Expanded. The native fight dealt damage at 92. Across the five fights, the average absolute error in health at 500 ticks fell from 31.2 to 16.8 HP.

To reproduce a gate sample use `QA/Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Chapter 3 -GateBoss -TimeoutSec 240`. Change the chapter for the other gates. For Underground use `-Chapter 4` and omit `-GateBoss`. Add `-Capture` to keep images in the private replay folder. These short encounters do not establish key progression.

## Campaign

Jun completed four linked Easy runs on the same executable, earning each key and entering Underground through the Fortress clear. The test recorded 17 stage clears and two Fortress retries. The fourth run ended at **137,350 points and 110 HP** with progress 4 saved. The private Play profile remained at progress 0. See [verification](VERIFICATION.md) for the build hash, score breakdown and test commands.

In the old Underground background the pink foreground hid both fighters even though their positions projected inside the screen. Underground now uses Fallen Garden, also seen in Darkness. The fixed encounter was checked visually in direct play and the linked campaign reached the Underground results screen. TTT2 still provides the fighters, Combot soldier models, animations, collision and arenas. The recordings show particular sequences and do not establish identical behavior across the roster.

## Repeat the comparison

Use a separate QA profile for each test. Supply the corresponding private Expanded capture folder and the QA output directories printed by the two builds.

```powershell
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Sustained -Chapter 3 -ObserveInput NEUTRAL -TimeoutSec 240
python -B QA/Compare.py --chapter 3 --ticks 1100 --spacing --pressure $expandedFolder $classic7Folder $classic13Folder
```

Omit `-ObserveInput NEUTRAL` for the Right runs. Chapters 0 through 3 are Backstreets through Fortress. For the late pairs add `-RankPair 3` in Darkness or `-RankPair 2` or `-RankPair 3` in Fortress. The `--spacing` report also prints the sustained comparison. Check for matching initial health and zero input mismatches. Compare fresh captures over their own common prefix because native starts and collision timing can vary between runs.
