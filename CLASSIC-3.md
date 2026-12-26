# Classic 3 gameplay comparison

The largest changes since [Classic 2](CLASSIC-2.md) are the second soldier's attacks, how two enemies share space, the first steps of a locked walk and movement after a hit. See [controls and local setup](CLASSIC-FORCE.md) and [test coverage](VERIFICATION.md).

## Soldier behavior

The local Expanded 1.6.0 comparisons used its supported US disc on Normal. In addition to the existing opening and boss recordings, eleven new input sequences covered retreat, reversal, lateral taps, attacks, stationary play and later pairs. Later pairs used an isolated script position with the player and camera placed before the encounter. Only the campaign replays tested continuous progression.

* Soldiers approach in bursts when the player retreats. A soldier with an expired decision timer can finish a dash. If the partner is in the same lane the trailing soldier steers to the side and checks for room at the boundary. The active attacker can give up the approach while cooling down. A committed attack stays with its owner.
* The second soldier retains alternate decision ticks and the shared attack lock. After a confirmed hit, either soldier can realign briefly before continuing. If an approaching soldier stays out of line for 12 ticks, a ready partner in reach can take over. Follow-ups still require a living, standing target, a legal side and depth, and native recovery. Normal difficulty retains its stage-specific string limits.
* Expanded uses the same underlying Crow move set for both soldiers. The local importer checks ten attack choices against nine native Combot clips. The live adapter checks the actor's table, animation, hit record, height, power and active window before issuing the selection. The second soldier can now jab, use mids and lows, launch and deliver the long kick. Previously it could only jab. Higher-rank openings draw on the later Darkness and Fortress pair tests.
* The main mid (296) starts at frame 15 in both games. The right kick (301) starts at 15 versus 16, and the long kick (3812) at 29 versus 32. The running kick (305) shares a 17-frame substitute with 300. Expanded's 305 connects at 7–8 out of a dash. The running kick substitute and long kick have different reach and recovery in TTT2. The direct pool covers 18 of 21 measured soldier contacts in three later Expanded pair recordings. Actions 356, 372 and 3811 were outside that pool.

## Movement and contact

The player now uses the fast part of the native walk when consecutive frames, direction and distance agree. Turns at long range begin with the looping walk. Guarding against an animation reset still prevents a whole cycle from being applied as one step. During a locked fight, a short vertical tap starts a nine-tick sidestep on release. It curves toward the opponent's initial side. A held vertical input and directional attacks retain their native uses.

The table shows travel in floor units from the first playable frame of Darkness with Xiaoyu. Each pair is forward displacement and depth displacement. The retreat comparison ends before Expanded changes input.

| Input and tick | Expanded | Classic 2 | Classic 3 |
| --- | ---: | ---: | ---: |
| Right 10 | 391, 0 | 132, 35 | 389, 0 |
| Right 20 | 657, 0 | 391, 102 | 657, 0 |
| Right 35 | 1,147, 130 | 881, 231 | 1,140, 151 |
| Left 75 | −963, −134 | −958, −251 | −971, −160 |

The Fortress floor limit now follows the banked camera position. Script triggers still follow scroll. The wall calculation matched all 11,265 sampled positions in 15 Expanded recordings, including both late Fortress pairs. This checks the wall calculation with recorded scroll values. The native camera and moving actors can still diverge.

Recoil now distinguishes the clean mid, low poke, jab, stationary stagger and selected boss falls. The adapter checks movement, animation, posture, life and tick sequence and sweeps the adjusted position against obstacles. It stops on interruptions. Guarded hits, air reactions, throws and unrecognized variants retain native motion. The damage formula and player move matching from Classic 2 remain in force. A match on damage arithmetic does not establish equivalent hit detection.

| Movement after contact | Expanded | Classic 3 |
| --- | ---: | ---: |
| Backstreets mid, tick 8 | 864 | 865 |
| Badlands low poke, tick 8 | 524 | 524 |
| Badlands gate kick, tick 38 | 2,526 | 2,527 |
| Fortress palm, tick 40 | 1,951 | 1,962 |
| Doctor lunge, tick 8 | 392 | 392 |

These are distances from the position at first HP loss. Intermediate positions can differ, especially the Fortress palm at tick 8 (1,192 versus 1,364). The initial Badlands low took 9 HP in Expanded and 13 in this build. The native hit region can change damage even when raw power matches. In the Darkness tap checks, Up moved about 724 units over nine ticks, versus 733 in Expanded. Down moved 664 in the TTT2 test. For comparison, the Expanded Down recording in Backstreets moved about 652. The starting angle and stage differed for Down.

## Nine Xiaoyu comparisons

Each pair reads **Expanded / Classic 3**. The clock starts when the lead CPU is playable. Each run held Right for 400 ticks. Close means within 1,536 floor units. Commands count the first attack input for the lead CPU. HP losses count distinct ticks on which either opponent damaged the player. The last column identifies the Classic 3 test build by the start of its SHA-256 digest.

| Encounter | Close | Command | First HP loss | HP losses | End HP | Build |
| --- | ---: | ---: | ---: | ---: | ---: | --- |
| Backstreets | 37 / 36 | 97 / 96 | 112 / 111 | 3 / 3 | 84 / 83 | 375D63B0 |
| Badlands | 38 / 37 | 91 / 89 | 105 / 103 | 4 / 3 | 70 / 79 | 0796D5F1 |
| Darkness | 41 / 37 | 84 / 80 | 102 / 97 | 3 / 2 | 73 / 91 | 6CA8C8AC |
| Mishima Fortress | 31 / 31 | 30 / 38 | 45 / 53 | 7 / 3 | 37 / 79 | 6CA8C8AC |
| Underground | 17 / 17 | 0 / 27 | 83 / 37 | 3 / 2 | 100 / 95 | 0796D5F1 |
| Backstreets gate | 64 / 64 | 97 / 103 | 107 / 113 | 2 / 2 | 105 / 100 | 8086D5B2 |
| Badlands gate | 64 / 64 | 81 / 84 | 101 / 104 | 3 / 3 | 63 / 64 | 0796D5F1 |
| Darkness gate | 64 / 64 | 79 / 84 | 126 / 94 | 3 / 4 | 110 / 100 | 8086D5B2 |
| Fortress gate | 46 / 42 | 38 / 51 | 50 / 63 | 3 / 1 | 61 / 102 | 7B58C2D3 |

These were independent comparisons of openings and final gates. Later stages started with a usable clock and the boss tests used the corresponding script checkpoint. They do not establish the timing of an entire campaign. See [verification](VERIFICATION.md) for the continuous run.

The Doctor closes on the same tick. His first probe whiffs in the Expanded Right replay, whereas the native substitute reaches the player. That accounts for the much earlier first damage. His larger lunge travels 1,668 units but still lands earlier in TTT2. Jin's first hit in Darkness and Heihachi's follow-up pressure in the Fortress also differ materially. Enemy choices after the opener remain sensitive to collision, facing, guard, recovery and the single-attacker rule. Other routes, difficulty levels, throws, air conversions and many character-specific responses need further measurement. In the repeat Fortress test the first two attack inputs were 84 ticks apart after the handoff fix, down from 373 when an obstructed soldier kept the turn. Expanded still landed more hits in that interval of play.

## Repeating the checks

Use your own installation and the same local reference recording for each comparison. Replay folders, binary samples, game data, profiles and generated headers remain private.

```powershell
python Import-Force.py --check
.\Build.ps1 -TestsOnly
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -Chapter 2
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -Chapter 2 -ObserveInput LEFT
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -Chapter 2 -ObserveInput UP
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -Chapter 3 -GateBoss
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Chapter 4
python QA/Compare.py --chapter 2 --travel $expandedRight $classicRight
python QA/Compare.py --chapter 3 --gate-boss $expandedGate $classicGate
.\QA\Smoke.ps1 -Goal Run -WithKeys -TimeoutSec 1050
python QA/Verify.py $campaign --clears 5 --strict --soldiers
```

The variables above refer to individual recording directories. Use the horizontal travel comparison with a matching Left or Right capture. A vertical input in Observe requests one tap after the first rendering frames. The soldier check requires the supported TU3 move bank and compares attack selection against the simulation trace. The campaign controller uses normal inputs. Its result can vary with the timing of those inputs.
