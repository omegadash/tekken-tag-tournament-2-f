# Classic 6 combat and campaign checks

[Play Classic Force](CLASSIC-FORCE.md) · [Verification](VERIFICATION.md) · [Previous comparison](CLASSIC-5.md)

## What changed in Fortress

In the Normal Fortress opening, Xiaoyu holds Right. The second soldier's standing kick knocks her down. In Expanded the jab and kick that follow both **miss** while she falls and gets up. Classic 5 waited for her to stand before sending the jab. An early Classic 6 experiment kept her upright and made the jab hit. That preserved the input timing but gave the player the wrong reaction.

The current build keeps the launch. The original soldier can finish a short, already committed string over the falling player. These animations consume their own recovery and the normal CPU turn. They cannot turn toward a new target or damage the player. Actor identity, health, partner delay, chain length and release from the native hit frames still govern the link. A fresh attack still has to wait for wake protection to end. The trace marks these missed continuations with `followThrough`.

| Event | Expanded | Classic 5 | Classic 6 |
| --- | ---: | ---: | ---: |
| Fortress partner mid | 212 | 214 | 213 |
| Fortress partner kick | 254 | 256 | 255 |
| Fortress partner jab | 298 | 396 | 299 |
| Fortress partner second kick | 324 | — | 325 |
| Fortress longest wait without a command, 500 ticks | 60 | 139 | 98 |
| Darkness rank 3 lead mid | 88 | 88 | 88 |
| Darkness rank 3 lead right kicks | 135, 183 | 135, 183 | 135, 183 |
| Darkness rank 3 next input | 231 | 276 | 231 |
| Darkness rank 3 partner first mid | 314 | 375 | 309 |

The first nine Fortress inputs in the final replay are within one tick of Expanded. The kick lands at **tick 272 for 23 damage** in both, leaving 37 HP through both misses. A dash means the command did not occur in that string. Individual hits still vary. One low poke did four more damage and the partner's mid did four less. Afterwards the partner chooses an uppercut at 401 in Classic, while Expanded starts a long kick at 368. By tick 500, Expanded has landed nine hits with no guards, against seven hits and one guard in Classic.

All seven damaging standing kicks in the nine Expanded recordings landed on region 8. The TTT2 kick sometimes contacted region 10 during the same upright hit. The damage hook translates that contact to region 8 only for the verified soldier kick outside guard, counter and airborne states. Other hit locations still matter. In later Darkness, a high-rank lead can follow repeated right kicks with the low poke if the preceding kick landed and the next move draw selects it. A supporting soldier can also take over the approach after a blocked long kick while the lead is cooling down.

## Sustained encounters

Each cell lists **Expanded / Classic 5 / Classic 6**. The same player, Normal difficulty, starting enemy HP and horizontal inputs are used within each comparison. Seven runs hold Right. The two idle runs leave the stick neutral. Tick zero is the first playable sample with that opponent. Each row stops at the first KO in any of the three recordings or at 1,100 ticks. Commands count button edges, including misses. A handoff is a change of attacking slot. Range is the median separation at input, in floor units. The second soldier may be absent or may never attack.

| Encounter | Ticks | Commands | Longest gap | Handoffs | Hits | Guards | HP left | First partner input | Median range |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Backstreets | 1100 | 9 / 9 / 9 | 157 / 135 / 135 | 0 / 0 / 0 | 5 / 7 / 7 | 0 / 0 / 0 | 58 / 38 / 38 | - / - / - | 1087 / 713 / 713 |
| Badlands | 881 | 13 / 9 / 9 | 108 / 149 / 149 | 3 / 3 / 3 | 9 / 7 / 7 | 0 / 2 / 2 | 0 / 38 / 38 | 356 / 383 / 383 | 1104 / 719 / 719 |
| Darkness | 750 | 11 / 9 / 9 | 102 / 123 / 123 | 2 / 3 / 3 | 8 / 7 / 7 | 0 / 0 / 0 | 0 / 31 / 31 | 240 / 252 / 252 | 1264 / 1083 / 1083 |
| Fortress | 500 | 12 / 10 / 10 | 60 / 139 / 98 | 2 / 2 / 1 | 9 / 10 / 7 | 0 / 0 / 1 | 9 / 0 / 37 | 212 / 214 / 213 | 1548 / 848 / 1356 |
| Darkness rank 3 | 738 | 12 / 11 / 9 | 116 / 92 / 129 | 3 / 4 / 2 | 8 / 9 / 7 | 1 / 1 / 0 | 14 / 0 / 10 | 314 / 375 / 309 | 1363 / 987 / 987 |
| Fortress rank 2 | 736 | 13 / 10 / 10 | 121 / 125 / 115 | 3 / 4 / 4 | 7 / 9 / 8 | 0 / 0 / 0 | 23 / 0 / 3 | 120 / 135 / 135 | 1584 / 1514 / 1339 |
| Fortress rank 3 | 839 | 14 / 11 / 12 | 100 / 118 / 131 | 7 / 6 / 7 | 10 / 7 / 10 | 1 / 3 / 0 | 17 / 25 / 0 | 122 / 135 / 135 | 1410 / 1148 / 1382 |
| Darkness idle | 1100 | 16 / 13 / 13 | 136 / 148 / 148 | 0 / 0 / 0 | 0 / 0 / 0 | 12 / 10 / 10 | 130 / 130 / 130 | - / - / - | 1297 / 1147 / 1147 |
| Fortress idle | 1100 | 18 / 15 / 17 | 178 / 146 / 123 | 4 / 6 / 5 | 1 / 3 / 4 | 13 / 11 / 11 | 118 / 85 / 73 | 164 / 235 / 191 | 1241 / 1156 / 1007 |

The late Darkness handoff moved from 61 ticks late to five ticks early. Its subsequent partner attacks are still sparse. The Fortress idle handoff improved by 44 ticks but remains 27 late. In that guard test, the first low kick took 12 HP just as in Expanded. Two later pokes and a right kick cost another 45 HP. Darkness idle kept all 130 HP in each comparison.

Several sustained results are unchanged. The Backstreets attacks still start closer than in Expanded. In the two later Fortress pairs, the median separation decreased in rank 2 and moved closer to the reference in rank 3. Different outcomes after the opening can change who moves next, how far apart the fighters are and whether a hit is guarded. These are individual playbacks. Repeated trials can vary.

## Soldier motion and reactions

The local importer checks 18 soldier clips. The running kick previously took 15 frames to become active. The new native jumping kick is active on frame 9, two frames after Expanded. It uses the other leg to get the same knockdown reaction as the standing kick. An earlier frame 8 substitute produced standing stun. Posture 25 during a verified jumping attack no longer cancels the attack. An interruption, life change, replacement actor or different move still invalidates it.

The controlled Fortress test requests six moves at legal starts. It asks for the second right kick through the ordinary branch and taps a direction if the player needs to get up. It checks the actor, motion, frame sequence, collision queries, contact, recovery and damage. This test measures what the clips do. Their selection frequency requires ordinary play.

| Action | Expanded active frames | TTT2 active frames | Observed result |
| --- | ---: | ---: | --- |
| 305 running kick | 7–8 | 9 | Guard on 9 |
| 376 rising right kick | 11–12 | 11–12 | Guard on 11 |
| 3805 follow-up | 15–16 | 15–16 | Guard on 15, no extra attack input |
| 373 rising attack | 11–12 | 14–15 | Guard on 14 |
| 375 rising left kick | 16 | 16 | Guard on 16 |
| 364 sweep | 27–29 | 23–25 | Hit on 23 for 18 damage |

The first rising right kick transitioned after 13 ticks. The rising left kick changed to the sweep after 52 ticks against a minimum of 51. Across the nine Expanded recordings, eight damaging 300 or 305 contacts had a full reaction window. All eight entered the same falling motion. Five uninterrupted, nonfatal falls returned to walking after 96 ticks. Two took airborne follow-ups and one was a KO. In the final Fortress opening the standing kick at 272 returned control after 91 ticks. The later Darkness running kick at 379 also took 91. The soldier finished the missed follow-up 43 ticks after the running kick input. Classic still protects the player through some real airborne follow-ups that connected in Expanded. The comparable recovery checks use the first native walking opportunity in Classic and the start of the walking motion in Expanded.

## Camera and Underground

When the torso approaches a screen edge, the camera can move parallel to the image plane and ease back as pitch catches up. This leaves stage scroll, walls, pitch, bank and projection unchanged. The live-body check returns false at zero life. The new projection field keeps tracking the torso through KO. Of 45 flags from Classic 5, 43 came after KO. Two were real misses during a Badlands fall. The camera tests include that position and a longer Darkness fall. The check measures projection and cannot detect occlusion.

The Doctor now probes at entry, moves roughly 535 units over 18 ticks and shifts stance before the first dive. The native probe starts on tick 1 against tick 0 in Expanded and misses in both Right replays. The dive needs more native startup time, so Classic submits it at 62 versus 74 in Expanded. Both deal **25 damage on tick 83**. For that particular upright dive the damage calculation translates TTT2's head contact to the torso region observed on all four Expanded dive contacts across two samples. Guard, counters and airborne damage still use the live combat state.

Later choices still differ. Over the first 400 ticks, Expanded hits at 83, 173 and 352 with 100 HP left. Classic hits at 83 and 345 with 80 HP left. In particular, Expanded's two-point airborne follow-up occurs during the native wake protection interval. The Doctor can turn toward an opponent beside him on landing.

## Boss openings

These are separate 400-tick Normal replays with Xiaoyu holding Right. All five pairs matched on first separation, starting boss HP and all 400 horizontal samples. The gate replays use the final duel directly. The linked campaign checks use Jun and include every earlier wave. Values below are **Expanded / Classic 6**.

| Boss encounter | First input | First hit | Damage on first hit | Hits | HP left |
| --- | ---: | ---: | ---: | ---: | ---: |
| Backstreets | 97 / 103 | 107 / 113 | 15 / 15 | 2 / 2 | 105 / 100 |
| Badlands | 81 / 84 | 101 / 104 | 31 / 45 | 3 / 3 | 63 / 64 |
| Darkness | 79 / 84 | 126 / 94 | 5 / 5 | 3 / 4 | 110 / 100 |
| Fortress | 38 / 51 | 50 / 63 | 19 / 28 | 3 / 1 | 61 / 102 |
| Underground | 0 / 1 | 83 / 83 | 25 / 25 | 3 / 2 | 100 / 80 |

The largest remaining life difference in these openings is at the Fortress gate. Expanded landed two later attacks that did not connect in the port. In Badlands, nearly identical remaining HP hides differences on the individual hits. The gate bosses still use their native TTT2 attacks.

## Reproducing the checks

Use a private local build with the supported TU3 data. The commands below use PowerShell 7.4 and a Python interpreter on PATH. Each launch uses its own profile. Allow time for four full campaigns.

```powershell
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Sustained -Chapter 3 -TimeoutSec 240
python -B QA/Compare.py --chapter 3 --sustained --ticks 1100 --pressure $expandedFolder $classicFolder
.\QA\Smoke-Moves.ps1
.\QA\Smoke.ps1 -Goal Throw -TimeoutSec 240
python -B QA/VerifyThrow.py $throwFolder
.\QA\Progression.ps1 -Difficulty Easy
```

Use the QA folder printed by each run and the corresponding private Expanded recording. For standing guard add `-ObserveInput NEUTRAL`. For the late Darkness pair use `-Chapter 2 -RankPair 3`. To check Underground alone use `-Goal Observe -Xiaoyu -WithKeys -Chapter 4` without sustained mode. Those shortcuts are excluded from the linked campaign test.

`Progression.ps1` starts at zero, checks each reward and copies the previous run's saved settings byte for byte. Supply earlier completed QA folders in order with `-Completed` to resume or audit the route. With all four directories it rechecks the whole sequence without running the game. The [verification record](VERIFICATION.md) identifies the actual builds, difficulties, results and limitations.
