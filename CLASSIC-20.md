# Classic 14 through 20

[Play Classic Force](CLASSIC-FORCE.md) · [Verification](VERIFICATION.md) · [Classic 13](CLASSIC-13.md)

In five gate fights the mean absolute difference in remaining player health fell from **16.8 to 7.6 HP** after 500 ticks. The first blocked mid and low kick in the neutral Fortress fight now match the reference displacement after eight ticks.

Across 7,578 shared ticks in nine soldier fights, attack counts and ranges were closer, but end-of-window health was farther away. The mean absolute gap grew from **8.0 to 11.3 HP**. The main remaining differences are partner positioning, the timing of attacks after falls and native collisions in crowds. This comparison uses the same recordings and start conditions for both builds.

## Changes in play

**Classic 14 · Enemy coordination.** A ready flanker can take over a blocked approach after twelve ticks. A committed swing still owns its turn. The follow-up to a guarded left kick can now reach the jab decision along the original attack line. A waiting Fortress partner takes a wider lane as the lead gives ground against standing guard. That leaves room for the kick and for the low attacker's return. A soldier caught in another soldier's strike can lose health or be knocked out without crediting a player hit.

**Classic 15 · Gate fights.** In Backstreets, Lei follows his right punch with the low and high kicks. The crouching jab used during testing added an extra hit where the reference entered a prone stance. The new sequence omits that jab. There is no dependable exit from the equivalent native prone stance. In Badlands, a landed crouching punch can prepare a second long kick. Range, life, side and wake-up protection still apply at input. The Darkness boss can turn out of a stalled approach and mix forward and short low punches. The Fortress boss can return to the palm. The Doctor can repeat the first post-dive probe when it connects. A trial that repeated even on a miss left the player at 105 HP after 500 ticks against 75 in Expanded, so a miss keeps the regular move draw.

**Classic 16 · Combat reactions.** A blocked mid, a low kick and two launches now use measured travel profiles on the accepted hit line. The standing guard returns a few units on the fourth step. The native clip, elapsed frames, health and movement must remain compatible. A new move, an interruption or an obstruction can shorten the travel. Native collision still determines whether a hit actually lands.

| Fortress neutral, first contact of each type | Expanded | Classic 13 | Classic 20 |
|---|---:|---:|---:|
| Blocked mid, displacement at +8 | 358 | 879 | 358 |
| First low kick, displacement at +8 | 793 | 360 | 793 |
| First low kick, contact tick | 180 | 186 | 172 |
| First low kick, damage | 12 | 12 | 12 |

Distances are rounded floor units from the contact tick. The later drifts differ. Expanded moves the defender 393 units by +15 on that block. The new build stays at 358. Fixing the guard alone also let a retreating kick get trapped against the supporting soldier. The wider entry lane above prevented that opening knockdown without changing the wake-up rules.

**Classic 17 · Soldier appearance and motion.** Retreating Combot soldiers can use the installed backwards walk. The game checks the active move table, clip names and attack windows before switching. A small change in direction keeps the animation from oscillating between forward and backward. The four ranks have matching stripes on the gauge and below the soldier. The marks move in screen space from the projected floor position. They do not change the model, pose or collision volume.

**Classic 18 · Movement, targeting and camera.** A held depth step straightens toward the stage lane. Manual locks and moves in progress take priority over automatic turns. A passing support fighter has less influence over the lock. A replacement stops inheriting the previous target's cooldown. The camera considers the active attacker or selected fighter inside 2,500 units, limiting displacement per tick and giving the player priority if both cannot fit.

**Classic 19 · Stage presentation.** Each chapter has its own loading and result illustration. Street cables, mesas, cave walls, fortress towers and underground vents distinguish the stages even when two chapters use the same arena. The GO arrows animate independently of the progress bar. Short synthesized movement and impact sounds mark the transition to free travel and stage clear. Music is unchanged. TTT2 supplies the live arenas, fighters and animations.

**Classic 20 · Regression coverage.** The native route test covers fighter IDs, costumes, difficulties, inherited progress, retries, CPU timers and rewards. The separate campaign test follows earned keys from a clean QA profile. It records the Doctor during combat as well as the result, so a projected camera position can be checked against the rendered picture. The gate comparison now reports command, contact, power, damage and actual HP losses separately.

## Soldier comparisons

Each cell reads **Expanded / Classic 13 / Classic 20**. These Normal Xiaoyu samples use the same US reference and horizontal input. Seven hold Right. The two idle probes use neutral input. Later pairs use isolated checkpoints. Each comparison starts at the first playable lead and runs to the earliest end of the shared encounter, player KO or 1,100 ticks. Repeated observations can differ.

A command is an attack input edge. Quiet is the longest interval without a new command. Handoffs count changes in the attacking soldier. Range is the median distance at attack input. A dash means no comparable observation.

| Encounter | Ticks | Commands | Quiet | Handoffs | Hits | Guards | HP left | First partner input | Range |
|---|---:|---|---|---|---|---|---|---|---|
| Backstreets | 1100 | 9 / 9 / 9 | 157 / 135 / 135 | 0 / 0 / 0 | 5 / 7 / 7 | 0 / 0 / 0 | 58 / 40 / 40 | - / - / - | 1087 / 1009 / 1009 |
| Badlands | 401 | 5 / 5 / 5 | 108 / 118 / 118 | 1 / 1 / 1 | 4 / 5 / 5 | 0 / 0 / 0 | 70 / 67 / 67 | 356 / 383 / 383 | 1021 / 1024 / 1024 |
| Darkness | 750 | 11 / 8 / 7 | 102 / 118 / 141 | 2 / 4 / 4 | 8 / 7 / 7 | 0 / 0 / 0 | 0 / 2 / 14 | 240 / 311 / 337 | 1264 / 1043 / 1000 |
| Fortress | 518 | 13 / 11 / 10 | 60 / 71 / 148 | 2 / 1 / 1 | 10 / 9 / 8 | 0 / 0 / 0 | 0 / 6 / 14 | 212 / 224 / 213 | 1571 / 1131 / 1169 |
| Fortress idle | 1100 | 18 / 14 / 16 | 178 / 266 / 171 | 4 / 5 / 6 | 1 / 1 / 2 | 13 / 13 / 11 | 118 / 118 / 108 | 164 / 169 / 155 | 1241 / 1083 / 1127 |
| Darkness rank 3 | 777 | 13 / 10 / 9 | 116 / 126 / 137 | 3 / 5 / 4 | 10 / 8 / 8 | 1 / 0 / 0 | 0 / 14 / 21 | 314 / 302 / 283 | 1432 / 1045 / 1137 |
| Darkness idle | 1100 | 16 / 11 / 14 | 136 / 156 / 156 | 0 / 0 / 0 | 0 / 0 / 0 | 12 / 9 / 14 | 130 / 130 / 130 | - / - / - | 1297 / 986 / 1091 |
| Fortress rank 2 | 883 | 16 / 11 / 13 | 121 / 128 / 107 | 3 / 4 / 5 | 9 / 8 / 9 | 0 / 1 / 1 | 0 / 12 / 11 | 120 / 123 / 128 | 1066 / 1169 / 1096 |
| Fortress rank 3 | 949 | 16 / 14 / 14 | 100 / 101 / 109 | 7 / 6 / 4 | 10 / 11 / 10 | 1 / 1 / 2 | 17 / 0 / 6 | 122 / 122 / 121 | 1408 / 1024 / 1046 |

### Spacing and friendly contact

The lead columns use ticks when all three samples have both player and lead present. Gap and absolute depth are medians. Close counts ticks inside 900 units. Pair ticks require both soldiers in every sample. Opposite counts ticks with the player between the soldiers along the stage. Both near counts both soldiers inside 1,536 units. Soldier HP drops and KOs cover the entire comparison window. The contact logs establish the source of damage.

| Encounter | Lead ticks | Gap | Depth | Close | Pair ticks | Opposite | Pair gap | Both near | HP drops | KOs |
|---|---:|---|---|---|---:|---|---|---|---|---|
| Backstreets | 1100 | 1156 / 1009 / 1009 | 85 / 13 / 13 | 33 / 162 / 162 | 0 | - / - / - | - / - / - | - / - / - | 0 / 0 / 0 | 0 / 0 / 0 |
| Badlands | 400 | 1261 / 910 / 910 | 148 / 57 / 57 | 34 / 77 / 77 | 360 | 0 / 0 / 0 | 958 / 1232 / 1232 | 56 / 34 / 34 | 0 / 1 / 1 | 0 / 1 / 1 |
| Darkness | 749 | 1285 / 1520 / 1427 | 737 / 730 / 560 | 81 / 74 / 169 | 531 | 0 / 0 / 258 | 1274 / 1191 / 1293 | 102 / 92 / 189 | 2 / 0 / 1 | 1 / 0 / 0 |
| Fortress | 517 | 1521 / 2016 / 2023 | 577 / 237 / 247 | 51 / 69 / 69 | 512 | 182 / 0 / 0 | 1739 / 1285 / 1182 | 83 / 63 / 47 | 0 / 0 / 0 | 0 / 0 / 0 |
| Fortress idle | 1100 | 1321 / 1358 / 1490 | 694 / 861 / 511 | 133 / 161 / 229 | 703 | 0 / 0 / 0 | 1093 / 1100 / 1100 | 248 / 372 / 169 | 4 / 0 / 2 | 3 / 0 / 1 |
| Darkness rank 3 | 776 | 1493 / 1431 / 1495 | 580 / 497 / 442 | 138 / 152 / 107 | 776 | 194 / 0 / 0 | 1952 / 1161 / 1099 | 233 / 268 / 234 | 0 / 0 / 2 | 0 / 0 / 0 |
| Darkness idle | 1100 | 1324 / 1052 / 999 | 860 / 617 / 619 | 98 / 395 / 426 | 0 | - / - / - | - / - / - | - / - / - | 0 / 0 / 0 | 0 / 0 / 0 |
| Fortress rank 2 | 882 | 1685 / 1632 / 2046 | 308 / 426 / 567 | 35 / 111 / 4 | 882 | 491 / 308 / 13 | 2248 / 1901 / 1426 | 125 / 161 / 75 | 1 / 1 / 0 | 0 / 0 / 0 |
| Fortress rank 3 | 948 | 1454 / 1149 / 1260 | 684 / 477 / 518 | 105 / 292 / 218 | 948 | 686 / 680 / 589 | 2012 / 1863 / 2040 | 268 / 462 / 463 | 1 / 0 / 0 | 0 / 0 / 0 |

Across the nine comparisons, mean absolute command-count error fell from 2.67 to 2.22. Median attack range error averaged 232 units in Classic 13 and 195 in Classic 20. The longest quiet interval was 20.6 ticks away from Expanded on average in Classic 13 and 25.6 ticks away here. These are single-run observations with each encounter weighted equally. The comparison windows can differ from those in the earlier report.

- **Standing guard.** The longest Fortress pause came down from 266 to 171 ticks against 178 in Expanded. The first two contacts with the player were a blocked mid and the partner's low. In the same encounter there were two allied damage events, one fatal, against four soldier HP losses and three KOs in Expanded. An additional low cost 10 HP. Darkness finished at full life in all three samples.
- **Moving fights.** Backstreets still scored two extra hits. In the ordinary Darkness opening, the first clean launch covered 434, 932, 1,129 and 2,606 floor units at +1, +4, +8 and +38 in both games. In the late Darkness pair the first four attacks landed at 103, 151, 199 and 245, dealing 14, 14, 14 and 9 in both games. The partner came in 31 ticks early.
- **Fortress.** At rank three, median separation between the soldiers was 2,040 against 2,012 in Expanded. Time with the player between them fell from 680 to 589 ticks against 686. The rank-two partner approached on the same side much more often than in Expanded. The difference persisted in repeat tests.

### Repeat observations

Four extra observations used the same executable and settings. They are separate from the nine-row averages. In the ordinary Darkness replay the partner again acted at 337 and the player ended the comparison with 14 HP. In Fortress, the first partner attack moved from 213 to 214, but the longest pause remained 147 ticks against 60 in Expanded.

With all three rank-two Fortress observations included, the common window shortened to 859 ticks, including 858 with both soldiers active. Expanded held opposite sides for 467 ticks and Classic 13 for 284. Classic 20 recorded **13, 13 and 284**. The second soldier started at 128, 128 and 123 respectively against 120 in Expanded. A similar first input does not guarantee the same path. All four repeats passed the input and contact checks.

## Gate bosses and Doctor

The same character and difficulty held Right over ticks 0 through 499. The columns again read **Expanded / Classic 13 / Classic 20**. The first contact includes zero-damage setups.

| Gate | First command | First contact | First damage | HP after 500 |
|---|---|---|---|---|
| Backstreets | 97 / 101 / 101 | 107 / 111 / 111 | 15 / 15 / 15 | 60 / 94 / 72 |
| Badlands | 81 / 82 / 82 | 101 / 102 / 102 | 31 / 31 / 31 | 41 / 72 / 52 |
| Darkness | 79 / 82 / 82 | 105 / 92 / 92 | 0 / 6 / 6 | 101 / 99 / 103 |
| Fortress | 38 / 37 / 37 | 50 / 49 / 49 | 19 / 19 / 19 | 39 / 55 / 27 |
| Doctor | 0 / 1 / 1 | 83 / 83 / 83 | 25 / 25 / 25 | 75 / 74 / 74 |

Across all five encounters the mean absolute difference in remaining HP fell from 16.8 to 7.6. In Backstreets, the late high kick landed at 462 for 36 against 459 for 45. The second Badlands kick landed at 320 for 31 against 315 for 31. Darkness still opens with a damaging attack at 92 instead of the setup at 105 and damage at 126. Fortress hit four times, with two of its later palms stronger than the observed sequence. The Doctor's opening dive matched tick 83 and 25 damage. The two small hits in Expanded at 173 and 352 did not land here. A later dive did 31 at 429 against 25 at 415. Similar closing health can hide a different sequence.

## Repeat the tests

Use private Expanded captures and the two separate QA folders printed by Smoke. The first command below collects the neutral Fortress case. Omit the neutral option for Right. Use chapter 2 with rank pair 3 or chapter 3 with rank pair 2 or 3 for the late openings.

```powershell
.\QA\Smoke.ps1 -Goal Observe -Chapter 3 -Xiaoyu -WithKeys -Sustained -ObserveInput NEUTRAL -TimeoutSec 240
python -B QA/Compare.py --chapter 3 --ticks 1100 --pressure --spacing $expanded $classic13 $classic20
.\QA\Smoke.ps1 -Goal Observe -Chapter 1 -Xiaoyu -WithKeys -GateBoss -TimeoutSec 240
python -B QA/Compare.py --chapter 1 --gate-summary --ticks 500 $expandedGate $oldGate $newGate
```

Use chapter 4 without `-GateBoss` for the isolated Doctor. The ordinary campaign reaches Underground through Fortress after three keys. [Verification](VERIFICATION.md) lists the linked runs and other checks.
