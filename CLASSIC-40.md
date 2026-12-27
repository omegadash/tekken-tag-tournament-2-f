# Classic 31 through 40

[Build and play](CLASSIC-FORCE.md) · [Verification](VERIFICATION.md) · [Classic 30](CLASSIC-30.md)

This is one cumulative build of the separate offline mode. For the comparison we used local Expanded 1.6.0 captures of the US disc, the earlier Classic 30 replays and fresh recordings of the port. Inputs were scripted. All ten highlight clips show the same final executable. The version numbers identify the changes shown by each clip.

## What changed

**31 · Space between soldiers.** The partner in the late Darkness pair can wait outside during the lead's string. A waiting fighter can finish an outward stride between decisions and brake at the edge of the desired range. The lead makes room after its probe. Movement still obeys body and wall collision.

**32 · Sustained pressure.** The higher ranks can finish a flank or run the last steps of an approach. In Fortress the support's opening low uses a different private wait from the same difficulty table. In Darkness the lead can count down its private timer during the late recovery of a missed jab. It still has to finish recovery and wait for the other soldier's lock to expire.

**33 · Hit reactions.** A clean oblique launch near the sloping Fortress wall can deflect and slide along the boundary. The floor sweep still checks each step. A clean low punch by the lead can carry the player beyond the first eight ticks. Both rules stop if the reaction, fighter or life state changes.

**34 · Contact.** The retreating kick can be rejected at long range when both its root and its swept pose are clear. When testing a second soldier for friendly contact, the game can consult the previous pose if it is still current for that actor. Native hit checks still have to accept the contact. The changes do not give a missed follow-through a second hit.

**35 · Attack choices.** After the player gets up across the line of a missed Fortress string, the same support can turn into the retreating kick. Rank-three choices include a repeated mid followed by a retreat on guard in Darkness and a lead jab into a low punch in Fortress. The decision depends on which soldier has the turn, available space, the last contact and the chain limit.

**36 · Gate fights.** Jin can complete a turn from the flank. The Doctor can face the visible target when lining up another attack. Heihachi resolves the neutral palm command before the game applies the saved facing to its verified startup. The direction stays fixed once chosen. Selected clean contacts use the hit regions observed in Expanded. Counters, airborne contacts and guards retain their own damage rules.

**37 · Controls and camera.** A forward walk can carry the last two steps from GO into combat. Both run inputs retain the short sprint carry. A changed target generation, turn or release cancels the carry. The camera starts making room for an approaching soldier between 3,300 and 2,500 floor units. The player and the primary threat have priority.

**38 · Soldier silhouettes.** The existing arm treatment now extends to the leg armor. Crow is slimmer, Falcon has flared boots, Hawk has wider thigh armor and Owl has heavier greaves. The model must pass both leg-chain checks. Otherwise only the arm fit applies. The adjustment preserves the ankle and wrist transforms, restores the local matrices after drawing and leaves collision alone. These are visual choices using the installed TU3 bodies.

**39 · HUD and sound.** The time award reflects the amount the timer actually accepts. The HUD shows the cap, marks the last ten seconds and offers a lock prompt during free movement. Stage colors, a gate latch and a defeat sound distinguish transitions. The game generates these short effects locally. The recordings are silent.

**40 · Validation and video.** The mixed input probe validates sprint travel, a full depth step, holding back, releasing and reacquiring lock and a pinned attack in the gameplay trace. The comparison tool can now measure displacement after each contact. The video cutter checks source timing and build identity, then produces individual chapters and a seekable reel. The previous reel and index are retained.

## Measured hit reactions

These distances are measured from the player's position on the contact tick. They include any movement once control returns. Each triplet is **Expanded / Classic 30 / Classic 40**. The moving Fortress sample is particularly useful because the low at tick 166 and the 23-damage kick at tick 272 coincide across all three captures.

| Contact | +1 | +8 | +15 | +25 | +32 | +38 |
|---|---|---|---|---|---|---|
| Lead low punch | 108 / 108 / 108 | 524 / 524 / 524 | 604 / 524 / 604 | 708 / 524 / 709 | 699 / 347 / 462 | 470 / 158 / 224 |
| Partner kick | 380 / 434 / 380 | 728 / 1129 / 728 | 950 / 1447 / 949 | 1273 / 1441 / 1271 | 1480 / 1438 / 1477 | 1485 / 1435 / 1374 |

The wall slide is much closer over the first 32 ticks. The last six still drift toward the center. The low punch similarly diverges after control begins to return. In this encounter the first ten commands match Expanded in order to within one tick, including the retreating kick that misses at range. The next lead attack starts at 432 against 429 and its follow-up differs.

## Soldier comparisons

The nine Normal Xiaoyu openings shared 7,250 ticks. Seven held Right and two used neutral input. The late pairs start at isolated checkpoints. The runs have the same initial health and horizontal inputs. Each window ends at the first encounter end, player KO or 1,100 ticks. Each triplet reads **Expanded / Classic 30 / Classic 40**. A dash means there was no observation.

A command counts a new attack input. Quiet measures the longest gap between commands. A handoff is a change of attacking soldier. Range is the median gap when issuing a command. Distances are rounded floor units.

| Encounter | Ticks | Commands | Quiet | Handoffs | Hits | Guards | HP left | First partner input | Range |
|---|---:|---|---|---|---|---|---|---|---|
| Backstreets | 1100 | 9 / 9 / 9 | 157 / 135 / 135 | 0 / 0 / 0 | 5 / 7 / 7 | 0 / 0 / 0 | 58 / 40 / 40 | - / - / - | 1087 / 1009 / 1009 |
| Badlands | 401 | 5 / 5 / 5 | 108 / 118 / 118 | 1 / 1 / 1 | 4 / 5 / 4 | 0 / 0 / 0 | 70 / 67 / 83 | 356 / 383 / 384 | 1021 / 1024 / 1024 |
| Darkness | 750 | 11 / 9 / 8 | 102 / 123 / 117 | 2 / 5 / 5 | 8 / 7 / 5 | 0 / 1 / 0 | 0 / 33 / 38 | 240 / 254 / 254 | 1264 / 1046 / 1133 |
| Fortress | 518 | 13 / 11 / 12 | 60 / 129 / 62 | 2 / 2 / 2 | 10 / 9 / 9 | 0 / 0 / 0 | 0 / 10 / 8 | 212 / 213 / 213 | 1571 / 1150 / 1210 |
| Darkness rank 3 | 695 | 11 / 10 / 9 | 116 / 117 / 116 | 3 / 4 / 2 | 7 / 9 / 9 | 1 / 0 / 0 | 28 / 0 / 8 | 314 / 284 / 312 | 1432 / 1045 / 1249 |
| Fortress rank 2 | 883 | 16 / 13 / 11 | 121 / 139 / 128 | 3 / 4 / 4 | 9 / 8 / 8 | 0 / 1 / 0 | 0 / 14 / 12 | 120 / 128 / 123 | 1066 / 1471 / 1053 |
| Fortress rank 3 | 875 | 14 / 13 / 14 | 100 / 133 / 108 | 7 / 4 / 6 | 10 / 9 / 11 | 1 / 2 / 2 | 17 / 3 / 0 | 122 / 122 / 122 | 1410 / 1087 / 1024 |
| Darkness idle | 1100 | 16 / 14 / 14 | 136 / 156 / 156 | 0 / 0 / 0 | 0 / 0 / 0 | 12 / 14 / 14 | 130 / 130 / 130 | - / - / - | 1297 / 1091 / 1091 |
| Fortress idle | 928 | 15 / 12 / 12 | 178 / 137 / 137 | 4 / 5 / 5 | 1 / 1 / 1 | 12 / 9 / 9 | 118 / 118 / 118 | 164 / 154 / 154 | 1134 / 1402 / 1402 |

### Spacing and friendly contact

Position samples require the same soldiers and player to be live across all three runs. Gap and absolute depth are medians. Close counts lead distances below 900. Opposite counts ticks with the player between the soldiers along the stage. Both near counts both distances below 1,536. The last two columns count soldier life losses and KOs across the full shared window.

| Encounter | Lead ticks | Gap | Depth | Close | Pair ticks | Opposite | Pair gap | Both near | HP drops | KOs |
|---|---:|---|---|---|---:|---|---|---|---|---|
| Backstreets | 1100 | 1156 / 1009 / 1009 | 85 / 13 / 18 | 33 / 162 / 163 | 0 | - / - / - | - / - / - | - / - / - | 0 / 0 / 0 | 0 / 0 / 0 |
| Badlands | 400 | 1261 / 910 / 910 | 148 / 57 / 47 | 34 / 77 / 75 | 360 | 0 / 0 / 0 | 958 / 1232 / 1233 | 56 / 34 / 31 | 0 / 1 / 0 | 0 / 1 / 0 |
| Darkness | 749 | 1285 / 1504 / 1576 | 737 / 396 / 299 | 81 / 22 / 128 | 531 | 0 / 0 / 0 | 1274 / 1184 / 1100 | 102 / 305 / 99 | 2 / 0 / 0 | 1 / 0 / 0 |
| Fortress | 517 | 1521 / 1843 / 1341 | 577 / 204 / 425 | 51 / 69 / 201 | 512 | 182 / 0 / 191 | 1739 / 1100 / 1294 | 83 / 86 / 126 | 0 / 0 / 0 | 0 / 0 / 0 |
| Darkness rank 3 | 694 | 1545 / 1240 / 1269 | 674 / 617 / 704 | 65 / 117 / 235 | 694 | 112 / 0 / 0 | 1927 / 1351 / 1743 | 160 / 274 / 106 | 0 / 0 / 0 | 0 / 0 / 0 |
| Fortress rank 2 | 882 | 1685 / 1590 / 1555 | 308 / 689 / 544 | 35 / 129 / 127 | 882 | 491 / 488 / 419 | 2248 / 1870 / 2220 | 125 / 345 / 113 | 1 / 0 / 1 | 0 / 0 / 0 |
| Fortress rank 3 | 874 | 1427 / 1128 / 1410 | 704 / 367 / 618 | 105 / 273 / 215 | 874 | 686 / 609 / 619 | 2051 / 1630 / 1890 | 234 / 434 / 366 | 1 / 0 / 0 | 0 / 0 / 0 |
| Darkness idle | 1100 | 1324 / 999 / 999 | 860 / 619 / 619 | 98 / 427 / 427 | 0 | - / - / - | - / - / - | - / - / - | 0 / 0 / 0 | 0 / 0 / 0 |
| Fortress idle | 927 | 1240 / 1591 / 1591 | 675 / 231 / 231 | 133 / 65 / 65 | 674 | 0 / 0 / 0 | 1032 / 927 / 927 | 284 / 63 / 63 | 3 / 3 / 3 | 2 / 2 / 2 |

### Average absolute error per encounter

Compare both columns to Expanded on these same windows. Each row has equal weight per encounter with observations. Lower is closer. Health and range still need work, and different starts can produce different follow-ups even with the same held input.

| Measure | Cases | Classic 30 | Classic 40 |
|---|---:|---:|---:|
| Attack commands | 9 | 1.56 | 1.78 |
| Longest pause (ticks) | 9 | 26.11 | 13.89 |
| Handoffs | 9 | 1.00 | 0.78 |
| Hits | 9 | 1.00 | 1.11 |
| Guards | 9 | 1.00 | 0.78 |
| Player HP | 9 | 13.33 | 14.00 |
| First partner input (ticks) | 7 | 12.86 | 8.29 |
| Range at command | 9 | 256.56 | 181.00 |
| Lead gap | 9 | 268.22 | 229.78 |
| Lead depth | 9 | 259.67 | 199.44 |
| Close lead (ticks) | 9 | 106.67 | 126.33 |
| Opposite sides (ticks) | 7 | 53.43 | 37.14 |
| Pair gap | 7 | 354.71 | 196.00 |
| Both near (ticks) | 7 | 140.43 | 70.00 |
| Soldier HP drops | 9 | 0.56 | 0.33 |
| Soldier KOs | 9 | 0.22 | 0.11 |

## Reading the differences

- In the ordinary Fortress pair the longest pause fell from 129 to 62 ticks against 60 in Expanded. The two soldiers straddled the player for 191 ticks against 182. Classic 30 recorded zero here. The lead also spent 201 ticks within 900 units against 51, so individual pressure is still too close.
- In the rank-two Fortress pair, both soldiers stayed close for 113 ticks against 125, down from 345. They were on opposite sides for 419 ticks against 491. In the rank-three pair the opening low and jab into crouch punch returned, but a later running attack replaced a jab. The port reached zero health with 17 still left in Expanded.
- The ordinary Darkness lead now gets a run-up. Its kick connected at 374 for 26, against 327 for 24. The player still had 38 HP at the reference KO. In the rank-three pair the partner started at 312 against 314 and repeated the mid. The second mid hit instead of being guarded. In both idle samples the final player HP matched despite differences in attack counts.
- The measurements are one matched sample per situation. Small differences in spawn timing can move a partner decision by a tick, change guard direction and alter later choices. Average error improved in 12 of the 16 measures. Command count, hits, remaining HP and very close lead time regressed. The samples cover specific fights with Xiaoyu. Other fighters and inputs need separate checks.

## Four stage gates and the Doctor

The same three builds are compared through 500 ticks of each isolated fight. The last column gives Xiaoyu's remaining HP. Contacts include guards and zero-damage catches. These tests use a three-key profile for quick access. The separate linked run earns the keys from zero.

| Gate | First command | First contact | First damage | HP after 500 |
|---|---|---|---|---|
| Backstreets | 97 / 101 / 101 | 107 / 111 / 111 | 15 / 15 / 15 | 60 / 72 / 72 |
| Badlands | 81 / 82 / 82 | 101 / 102 / 102 | 31 / 31 / 31 | 41 / 51 / 51 |
| Darkness | 79 / 116 / 116 | 105 / 126 / 126 | 0 / 5 / 5 | 101 / 105 / 105 |
| Fortress | 38 / 37 / 37 | 50 / 49 / 49 | 19 / 19 / 19 | 39 / 61 / 39 |
| Doctor | 0 / 1 / 1 | 83 / 83 / 83 | 25 / 25 / 25 | 75 / 74 / 77 |

- The Fortress palms landed at 49, 162, 271 and 406 against 50, 162, 271 and 406. All four damage amounts matched at 19, 22, 28 and 22. A clean fourth palm is distinct from the stronger third one.
- In Darkness, Jin's third damaging contact moved from 391 to 369, matching Expanded. His fourth was still 17 ticks late. His native opening bypasses the original zero-damage catch. The last four damage points at 492 were missing.
- The Doctor's opening matched at tick 83 for 25. Expanded then dealt 2, 3 and 25 at 173, 352 and 415. Classic 40 dealt 25 and 3 at 327 and 460. The second dive now uses the observed damage when it connects cleanly, but the Doctor's sequence and timing still differ.
- The Backstreets and Badlands outcomes were unchanged. The former closed 12 HP high and the latter missed a late 10-damage contact. Mean absolute error in player health across the five gates fell from 9.8 to 5.6 HP. Most of that improvement comes from Fortress.

## Repeating a measurement

Use the private reference folder for the relevant checkpoint and the QA folders printed by each build. For the first example use a regular Fortress walk. Use the matching paired checkpoint for the second. Run the third against the Fortress gate.

```powershell
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Chapter 3 -Sustained -TimeoutSec 300
python -B QA/Compare.py --chapter 3 --reactions --ticks 400 $expanded $classic30 $classic40
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Chapter 3 -RankPair 2 -Sustained -TimeoutSec 300
python -B QA/Compare.py --chapter 3 --pressure --spacing --ticks 1100 $expandedPair $oldPair $newPair
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Chapter 3 -GateBoss -TimeoutSec 300
python -B QA/Compare.py --chapter 3 --gate-summary --ticks 500 $expandedGate $oldGate $newGate
```

For the Doctor use chapter 4 and omit `-GateBoss`. For the two stationary observations use `-ObserveInput NEUTRAL`. See [verification](VERIFICATION.md) for the campaign, control probe and local recording steps.
