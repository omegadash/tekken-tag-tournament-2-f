# Classic 21 through 30

[Build and play](CLASSIC-FORCE.md) · [Verification](VERIFICATION.md) · [Previous measurements](CLASSIC-20.md)

This is one cumulative Windows build of the offline mode. All ten highlights use the same executable. The reference measurements are from the local US disc running with Expanded 1.6.0. The test inputs are scripted. The clips show the port only.

## What changed

**21 · Sustained pressure.** After the second crouching punch in the moving Fortress opening the lead's private attack clock can reload sooner. This changes when the lead can take over from the support. In Darkness the second soldier can close after the first launch during the get-up. The wake check still prevents starting a new strike on a protected player.

**22 · Flanking.** The rank-two Fortress support moves out of the shared lane, crosses behind the player, then brakes when a held step would carry it past the outside position. A higher-rank support already able to turn on a close flank can finish its approach before giving up the turn. Both cases still depend on current positions and private attack waits.

**23 · Contact and displacement.** A clean hit from a known substitute motion can map to the body region measured in Expanded. The rules distinguish the Badlands low and rising mid, the jab, and the late Fortress sweep. They leave guarded hits, counters and airborne contacts alone. A straight kick or crouch punch must miss the forward corridor on both the actor and swept pose before the hit is rejected. The post-launch jab has a separate outer limit. In Darkness the first launch moved the player 1,129 units in eight ticks and 2,606 in 38, matching the sample. In Fortress the second soldier's launch moved 1,129 units in eight ticks against 728. Later positions can converge despite a different flight.

**24 · Soldier attacks and defense.** An opening kick can give way to a standing probe after a launch. The support can break away with a retreating kick after a long chain. The lead can cover a low entry with a standing mid and follow a block with a crouching punch and retreat. These are choices available after turn arbitration. Damage, blocks, interruptions and whiffs still resolve during play.

**25 · Gate encounters.** The local TU3 commands now allow time for Lei's floor sequence, Jin's setup and recovery and Heihachi's approach between palms. The two builds have different throws and stances. For example Jin can delay his strike without playing the original catch. We tested a repeated Doctor probe and removed it when its miss also displaced his later lunge. The final Doctor behavior is unchanged from Classic 20.

**26 · Movement and targeting.** Forward walking has a planted step and the run has a short acceleration curve. On an open approach, a sprint can carry through a wave boundary for up to nine ticks while forward remains held. This applies to either run input. The sprint button becomes a target control in combat. Releasing forward, turning, attacking, losing clearance or pinning a target ends the carry. Recovery consumes interrupted depth taps. The host stride checks covered 1,655 units in the walk sample and 1,829 in the run sample.

**27 · Soldier presentation.** Crow, Falcon, Hawk and Owl retain the installed Combot rig. The render pass narrows or widens their upper arm and forearm armor while preserving elbow and hand positions. It checks both parent chains and restores the local matrices after drawing. Lateral movement uses the two checked walk clips from the native bank, with different thresholds by rank. A single intervening CPU tick can hold the gait instead of restarting it. There is no new evasion window.

**28 · Camera and environments.** When the third fighter fits within the available camera bounds, framing accounts for that fighter as well. The primary threat and player retain priority. The correction eases back after a crossing. The arena edges carry stage-specific rain, dust, motes, sparks or light effects. The underlying stages are the installed TU3 environments. Darkness and Underground still share Fallen Garden.

**29 · HUD and feedback.** A short gauge shows the time actually credited on a KO, including the timer cap. The clear panel slides in and reveals its tally in stages. Short procedural effects punctuate the KO and tally. The video recorder opens no audio device, so these cues are heard only in the game.

**30 · Integrated validation.** The linked campaign uses the preceding run's saved settings across all four starts. A separate roster verifier checks the selected difficulty, menu inputs, fighter IDs, active models, simulation ticks and soldier starts. Source recordings and the annotated reel stay in the private workspace.

## Soldier comparisons

The nine Normal Xiaoyu openings shared 7,356 ticks. Seven held Right and two used neutral input. The late pairs start from isolated checkpoints. Each comparison uses identical starting health and horizontal inputs through the earliest end of the shared encounter, player KO or 1,100 ticks. Each three-part cell reads **Expanded / Classic 20 / Classic 30**. A dash means there was no observation.

The first ten commands of the moving Fortress pair matched in order and were within one tick of Expanded. The support's retreating kick still connected at 398 where the reference missed. In the stationary test, the first six moves matched in order. The player finished on 118 HP and two soldiers were knocked out, both matching Expanded. In Badlands the opening low and mid did 9 and 18 damage, matching both reference contacts.

In Darkness the opening kick did 23, the standing probe missed, then the partner hit for 10. The partner started at 254 against 240. Later the lead missed the reference's running attack and the player retained 33 HP at the reference KO. Rank-three Darkness went the other way. The new run ended at zero against 28, despite a nearly identical longest pause.

A command counts a new attack input. Quiet measures the longest gap between commands. A handoff is a change of attacking soldier. Range is the median gap when issuing a command. Distances are rounded floor units.

| Encounter | Ticks | Commands | Quiet | Handoffs | Hits | Guards | HP left | First partner input | Range |
|---|---:|---|---|---|---|---|---|---|---|
| Backstreets | 1100 | 9 / 9 / 9 | 157 / 135 / 135 | 0 / 0 / 0 | 5 / 7 / 7 | 0 / 0 / 0 | 58 / 40 / 40 | - / - / - | 1087 / 1009 / 1009 |
| Badlands | 401 | 5 / 5 / 5 | 108 / 118 / 118 | 1 / 1 / 1 | 4 / 5 / 5 | 0 / 0 / 0 | 70 / 67 / 67 | 356 / 383 / 383 | 1021 / 1024 / 1024 |
| Darkness | 750 | 11 / 7 / 9 | 102 / 141 / 123 | 2 / 4 / 5 | 8 / 7 / 7 | 0 / 0 / 1 | 0 / 14 / 33 | 240 / 337 / 254 | 1264 / 1000 / 1046 |
| Fortress | 518 | 13 / 10 / 11 | 60 / 148 / 129 | 2 / 1 / 2 | 10 / 8 / 9 | 0 / 0 / 0 | 0 / 14 / 10 | 212 / 213 / 213 | 1571 / 1169 / 1150 |
| Fortress idle | 928 | 15 / 12 / 12 | 178 / 171 / 137 | 4 / 4 / 5 | 1 / 2 / 1 | 12 / 8 / 9 | 118 / 108 / 118 | 164 / 155 / 154 | 1134 / 1212 / 1402 |
| Darkness rank 3 | 695 | 11 / 8 / 10 | 116 / 137 / 117 | 3 / 3 / 4 | 7 / 8 / 9 | 1 / 0 / 0 | 28 / 21 / 0 | 314 / 283 / 284 | 1432 / 1112 / 1045 |
| Darkness idle | 1100 | 16 / 14 / 14 | 136 / 156 / 156 | 0 / 0 / 0 | 0 / 0 / 0 | 12 / 14 / 14 | 130 / 130 / 130 | - / - / - | 1297 / 1091 / 1091 |
| Fortress rank 2 | 883 | 16 / 13 / 13 | 121 / 107 / 139 | 3 / 5 / 4 | 9 / 9 / 8 | 0 / 1 / 1 | 0 / 11 / 14 | 120 / 128 / 128 | 1066 / 1096 / 1471 |
| Fortress rank 3 | 981 | 17 / 15 / 15 | 100 / 109 / 133 | 7 / 4 / 5 | 11 / 10 / 9 | 1 / 2 / 3 | 0 / 6 / 3 | 122 / 121 / 122 | 1348 / 1046 / 1058 |

### Spacing and friendly contact

Position samples require the same soldiers and player to be live across all three runs. Gap and absolute depth are medians. Close counts lead distances below 900. Opposite counts ticks with the player between the soldiers along the stage. Both near counts both distances below 1,536. The last two columns count soldier life losses and KOs across the full shared window.

| Encounter | Lead ticks | Gap | Depth | Close | Pair ticks | Opposite | Pair gap | Both near | HP drops | KOs |
|---|---:|---|---|---|---:|---|---|---|---|---|
| Backstreets | 1100 | 1156 / 1009 / 1009 | 85 / 13 / 13 | 33 / 162 / 162 | 0 | - / - / - | - / - / - | - / - / - | 0 / 0 / 0 | 0 / 0 / 0 |
| Badlands | 400 | 1261 / 910 / 910 | 148 / 57 / 57 | 34 / 77 / 77 | 360 | 0 / 0 / 0 | 958 / 1232 / 1232 | 56 / 34 / 34 | 0 / 1 / 1 | 0 / 1 / 1 |
| Darkness | 749 | 1285 / 1427 / 1504 | 737 / 560 / 396 | 81 / 169 / 22 | 531 | 0 / 258 / 0 | 1274 / 1293 / 1184 | 102 / 189 / 305 | 2 / 1 / 0 | 1 / 0 / 0 |
| Fortress | 517 | 1521 / 2023 / 1843 | 577 / 247 / 204 | 51 / 69 / 69 | 512 | 182 / 0 / 0 | 1739 / 1182 / 1100 | 83 / 47 / 86 | 0 / 0 / 0 | 0 / 0 / 0 |
| Fortress idle | 927 | 1240 / 1616 / 1591 | 675 / 262 / 231 | 133 / 73 / 65 | 570 | 0 / 0 / 0 | 1300 / 1100 / 1056 | 180 / 95 / 63 | 3 / 2 / 3 | 2 / 1 / 2 |
| Darkness rank 3 | 694 | 1545 / 1520 / 1240 | 674 / 407 / 617 | 65 / 107 / 117 | 694 | 112 / 0 / 0 | 1927 / 1100 / 1351 | 160 / 180 / 274 | 0 / 1 / 0 | 0 / 0 / 0 |
| Darkness idle | 1100 | 1324 / 999 / 999 | 860 / 619 / 619 | 98 / 426 / 427 | 0 | - / - / - | - / - / - | - / - / - | 0 / 0 / 0 | 0 / 0 / 0 |
| Fortress rank 2 | 882 | 1685 / 2046 / 1590 | 308 / 567 / 689 | 35 / 4 / 129 | 882 | 491 / 13 / 488 | 2248 / 1426 / 1870 | 125 / 75 / 345 | 1 / 0 / 0 | 0 / 0 / 0 |
| Fortress rank 3 | 980 | 1475 / 1223 / 1074 | 690 / 531 / 305 | 105 / 250 / 379 | 980 | 686 / 621 / 715 | 1998 / 2036 / 1538 | 268 / 478 / 540 | 1 / 0 / 1 | 0 / 0 / 0 |

The rank-two Fortress support opened at tick 128 on both port builds. The new pair stayed on opposite sides for 488 of 882 ticks against 491 in Expanded. They were also both close for 345 ticks against 125. In the ordinary moving Fortress sample neither port build reached the opposite side for a single tick against 182 in Expanded. The rank-two result is specific to that encounter.

### Average absolute error per encounter

Compare both columns to Expanded on these same windows. Each row has equal weight per encounter with observations. Lower is closer. Health and range still need work, and different starts can produce different follow-ups even with the same held input.

| Measure | Cases | Classic 20 | Classic 30 |
|---|---:|---:|---:|
| Attack commands | 9 | 2.22 | 1.67 |
| Longest pause (ticks) | 9 | 25.56 | 26.11 |
| Handoffs | 9 | 0.89 | 0.89 |
| Hits | 9 | 1.00 | 1.11 |
| Guards | 9 | 1.00 | 1.11 |
| Player HP | 9 | 9.22 | 12.11 |
| First partner input (ticks) | 7 | 24.86 | 12.86 |
| Range at command | 9 | 187.00 | 252.89 |
| Lead gap | 9 | 275.67 | 279.56 |
| Lead depth | 9 | 223.22 | 265.00 |
| Close lead (ticks) | 9 | 98.22 | 118.44 |
| Opposite sides (ticks) | 7 | 156.43 | 46.57 |
| Pair gap | 7 | 391.00 | 380.14 |
| Both near (ticks) | 7 | 72.86 | 135.86 |
| Soldier HP drops | 9 | 0.67 | 0.44 |
| Soldier KOs | 9 | 0.33 | 0.22 |

## Four gates and the Doctor

All five encounters held Right over 500 ticks. Columns again read **Expanded / Classic 20 / Classic 30**. The first contact includes zero-damage setups.

| Gate | First command | First contact | First damage | HP after 500 |
|---|---|---|---|---|
| Backstreets | 97 / 101 / 101 | 107 / 111 / 111 | 15 / 15 / 15 | 60 / 72 / 72 |
| Badlands | 81 / 82 / 82 | 101 / 102 / 102 | 31 / 31 / 31 | 41 / 52 / 51 |
| Darkness | 79 / 82 / 116 | 105 / 92 / 126 | 0 / 6 / 5 | 101 / 103 / 105 |
| Fortress | 38 / 37 / 37 | 50 / 49 / 49 | 19 / 19 / 19 | 39 / 27 / 61 |
| Doctor | 0 / 1 / 1 | 83 / 83 / 83 | 25 / 25 / 25 | 75 / 74 / 74 |

- In Backstreets the second hit moved from 218 to 323 against 337. It still dealt 7 instead of 10. The high kick did 36 against 45.
- The first four Badlands hits now match in damage at 31, 5, 31 and 12. The fourth is 26 ticks late. A final 10 is absent.
- In Darkness the first two damaging hits now match both tick and damage at 126 for 5 and 288 for 10. The non-damaging setup at 105 has no equivalent in the port. The remaining hits are late.
- The first three Fortress hits match within a tick at 49, 162 and 271 for 19, 22 and 28. Expanded has another palm at 406 for 22. Its absence costs more at the end of the window than the earlier surplus damage in Classic 20.
- The Doctor lands the opening dive at 83 for 25. The hits at 173 for 2 and 352 for 3 are missing. The next dive comes at 429 for 31 against 415 for 25.

Across the five fights, mean absolute error in remaining health after 500 ticks increased from 7.6 to 9.8 HP. Use the hit sequence together with the closing health when evaluating future changes.

## Repeating the comparison

Supply your own private Expanded reference folders and the separate QA paths printed by the scripts. The old and new captures must use matching chapters, controls and checkpoint ranks.

```powershell
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Chapter 3 -RankPair 2 -Sustained -TimeoutSec 300
python -B QA/Compare.py --chapter 3 --pressure --spacing --ticks 1100 $expanded $classic20 $classic30
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Chapter 3 -GateBoss -TimeoutSec 300
python -B QA/Compare.py --chapter 3 --gate-summary --ticks 500 $expandedGate $oldGate $newGate
```

For the Doctor use chapter 4 and omit `-GateBoss`. Omit `-RankPair` for regular encounters. Use `-ObserveInput NEUTRAL` for standing guard. See [verification](VERIFICATION.md) for linked play, roster checks and replay recording.
