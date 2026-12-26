# Classic 4 soldier combat

[Play Classic Force](CLASSIC-FORCE.md) · [Verification](VERIFICATION.md) · [Classic 3 baseline](CLASSIC-3.md)

## How the two soldiers attack

Classic 4 uses two clocks per soldier. One controls the soldier's next independent attack. The other keeps the partner from starting an attack too soon. Expanded also pauses the partner's decisions briefly. Its second soldier makes decisions on alternate ticks. The original difficulty and stage tables still set waits, off-target odds and maximum string length.

Some continuation inputs leave both clocks running. For instance, in the Fortress opening, the jab at tick 77 resets the partner delay, the crouching poke at 105 leaves it alone and the next poke at 152 resets it again. Classic 4 infers that choice from the previous move and button variant. The original candidate table and random sequence are not reproduced. The same clock rules apply to both opponents. New strings still apply a full lock.

* The partner can move into the free lane as the shared wait expires. It can take the turn during the lead's recovery if the last active frame has passed, a link is no longer pending and the partner can attack or finish a closing dash. The outgoing fighter still has to recover.
* Follow-ups check the original fighter, life, move, side, player posture, range and active frames. A close hit at an angle can continue along the committed line after recoil. Travel during the strike uses that initial direction, with floor and body checks. A downed player can be pursued but remains protected against new attacks.
* A link and a return to neutral have different times. The main mid can link after 47 ticks for the lead or 42 for the second soldier, with 53 ticks to neutral. The jab uses 28 and 37. The crouching poke uses 46 and 48. Unmeasured returns for the three added attacks stay with TTT2. The live clip must leave its validated active frames before the adapter can shorten recovery.
* Move selection uses rank, prior move, distance, sustained running and position in the string. Past choices expire. The later Fortress leads slow down before the long kick. The higher ranks can follow a mid with repeated right kicks. These are choices during live combat. The replay inputs and reference recordings stay outside the game.

## Move coverage

The importer now verifies **13 distinct native clips for 13 soldier actions**, up from nine clips for ten choices. Both soldiers use the same checked pool. Each actor's live animation and hit data must still match. The original attack power remains separate from the native animation.

| Action | Expanded active frames | TTT2 active frames | Use |
| --- | ---: | ---: | --- |
| 295 | 8 | 10 | Jab |
| 296 | 15 | 15 | Main mid |
| 300 | 18 | 17 | Standing kick |
| 301 | 16 | 15–16 | Right kick |
| 305 | 7–8 | 15–17 | Separate running right kick |
| 353 | 14–15 | 14 | Crouching poke |
| 354 | 11–12 | 14 | Uppercut |
| 355 | 16 | 17 | Low kick |
| 356 | 15 | 15 | Added low kick |
| 372 | 10–11 | 13 | Added mid |
| 3808 | 20 | 18 | Low attack |
| 3811 | 16–26 | 19–23 | Added advancing mid |
| 3812 | 32–35 | 29–30 | Long kick |

The running kick used to share the standing kick. Its own animation starts two frames faster and still starts eight frames later than Expanded. A candidate for 300 with matching startup pulled the player toward the attacker in the Darkness test. The retained 17-frame kick sends the player away. The table describes attack windows. Reach, guard, counter state and actual contact depend on the live fight.

## Direct comparison

These tests use Xiaoyu on Normal holding Right for 400 playable simulation ticks. Tick zero is the first playable sample with the lead opponent alive. Each pair of numbers is **Expanded 1.6.0 / Classic 4**. The input columns show the first attack command per soldier, including attempts that miss. A dash means no such command during the sample. Damage counts separate drops in HP. All three later pairs start at an isolated script position in both games.

| Encounter | Initial range | Lead input | Partner input | First damage | Damaging hits | HP left |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Backstreets | 4868 / 4897 | 97 / 96 | - / - | 112 / 111 | 3 / 3 | 84 / 88 |
| Badlands | 4868 / 4897 | 91 / 89 | 356 / 382 | 105 / 103 | 4 / 5 | 70 / 60 |
| Darkness | 5120 / 5120 | 84 / 80 | 240 / 366 | 102 / 97 | 3 / 3 | 73 / 78 |
| Fortress | 5680 / 5680 | 30 / 31 | 212 / 213 | 45 / 46 | 7 / 7 | 37 / 50 |
| Darkness rank 3 | 6434 / 6425 | 88 / 88 | 314 / - | 103 / 103 | 5 / 2 | 63 / 100 |
| Fortress rank 2 | 5367 / 5363 | 60 / 53 | 120 / 135 | 128 / 145 | 4 / 5 | 74 / 79 |
| Fortress rank 3 | 5208 / 5205 | 53 / 54 | 122 / 135 | 142 / 153 | 4 / 5 | 86 / 78 |

The four openings in [Classic 3](CLASSIC-3.md) recorded 3, 3, 2 and 3 damaging hits respectively. The strongest improvement is the Fortress opener. The lead uses 296 → 295 → 353 → 353 → 295. In Expanded the inputs occur at ticks 30, 77, 105, 152 and 198. Classic 4 issues them at 31, 78, 106, 152 and 198. The first gap was 84 ticks in Classic 3. It is now 47 in both games. The second soldier starts the mid at 213 while the first finishes recovering. Expanded starts it at 212. Expanded then follows with a kick at 254. The TTT2 partner waits until 389 for a jab, and its mid causes 14 damage instead of 18. The last hit in Classic 4 lands at tick 399. A previous test on `A18B4F01` had the partner start at 214 and recorded six damaging hits. One tick of variation in the second soldier's decisions can change the total inside a fixed window.

Backstreets now repeats the mid three times. Damage on the last hit differs. Badlands starts with the same crouching poke, mid and jab within two ticks per input, then inflicts an extra hit in this replay. In the Darkness opening, both versions record three damaging hits but the partner's first input comes 126 ticks late. In the later Darkness pair the lead starts the mid and right kick on the same two ticks, 88 and 135. TTT2 recoil moves the target off the original line and the string ends early. Expanded repeats the kick at 183. The partner has no attack input in the first 400 ticks of that Classic sample.

In the later Fortress pairs both leads open with 3812 and miss, just as they do in Expanded. The attacker's measured retreat by tick 30 is about 605 floor units in Expanded. Classic applies up to 600 along its starting axis, subject to obstacles. The long kick goes through the return move 3813 in the recordings. It no longer branches into another attack during that return. The rank 2 partner opens with the jab 15 ticks late. The rank 3 partner opens with the low kick 13 ticks late. Both pairs land one extra hit within the comparison window.

These tests describe seven fixed situations. They do not establish identical random choices, defense, collision, player movement, boss behavior or full-stage difficulty.

## Repeat the comparison

Use private recordings from the supported installation and matching QA folders. The pressure report prints separate button edges, animation entry and exit, time between attacks and contacts for both soldiers. A missing attribution is marked `CPU?`. Forward input is checked independently of relative facing. The isolated rank option only accepts rank 3 in Darkness or ranks 2 and 3 in the Fortress.

```powershell
python Import-Force.py --check
.\Build.ps1 -TestsOnly
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -Chapter 3 -WithKeys
python QA/Compare.py --pressure --chapter 3 --ticks 400 $expandedOpening $classicOpening
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -Chapter 2 -RankPair 3 -WithKeys
python QA/Compare.py --pressure --chapter 2 --ticks 400 $expandedPair $classicPair
.\QA\Smoke.ps1 -Goal Run -WithKeys -TimeoutSec 1050
python QA/Verify.py $campaign --clears 5 --strict --soldiers
```

The last command requires a full clear. See [verification](VERIFICATION.md) for the scope of the recorded campaign and its camera failures. This pass focused on soldiers. Doctor and gate boss differences from Classic 3 remain open.
