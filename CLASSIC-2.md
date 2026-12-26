# Classic 2 gameplay comparison

This update to `tekken-force-classic` compares Normal difficulty against the locally supplied Tekken 3 Expanded 1.6.0 installation and its US disc. See [build and controls](CLASSIC-FORCE.md) and [campaign results](VERIFICATION.md).

## What was measured

The Expanded harness recorded actor positions, moves, HP, CPU timers, inputs and camera state at vertical blank. Xiaoyu held Right in both games. Separate runs added left punches, double-tapped forward or used Jun. Controller input and logs stayed in test profiles.

The later Expanded openings were entered independently with the chapter selected before loading and a 60-second clock for stages that normally inherit time. Early tests that loaded with no remaining time were discarded. The four gate probes started from the final script event and camera region, before the original boss loaded. The TTT2 gate replays start directly at the equivalent fight with a fresh CPU state. Neither setup measures the effect of earlier kills or the boss entrance sequence. Combat, enemy decisions and damage in the reference proceeded under the installed Expanded game code.

The table covers 400 consecutive playable ticks per encounter, starting when the lead soldier or boss is active. Every pair held Right for all 400. Each cell lists **Expanded / Classic 2**. Close range means the lead opponent first came within 1,536 floor units. The first command refers to the lead CPU slot, while damage can come from either opponent. A command can miss, be blocked or enter a different native move.

| Opening | First close, ticks | First command, ticks | First HP loss, ticks | HP at end |
| --- | ---: | ---: | ---: | ---: |
| Backstreets | 37 / 36 | 97 / 96 | 112 / 106 | 84 / 79 |
| Badlands | 38 / 37 | 91 / 77 | 105 / 87 | 70 / 78 |
| Darkness | 41 / 43 | 84 / 82 | 102 / 99 | 73 / 64 |
| Mishima Fortress | 31 / 43 | 30 / 51 | 45 / 61 | 37 / 43 |
| Underground | 17 / 22 | 0 / 31 | 83 / 41 | 100 / 93 |

The Doctor's first 3-power attack misses in Expanded. TTT2 approaches before issuing the substitute crouching strike and connects earlier. Its larger 25-power lunge lands at tick 99 versus tick 83. The gap in the Fortress includes a slower initial walk in a locked duel and different steering for two opponents. Matching the health totals alone would conceal those differences.

## Four gate fights

The bosses below follow Xiaoyu's route. Other fighters can draw different bosses. The same input and tick definitions apply.

| Gate opponent | First close, ticks | First command, ticks | First HP loss, ticks | HP at end |
| --- | ---: | ---: | ---: | ---: |
| Backstreets | 64 / 68 | 97 / 108 | 107 / 118 | 105 / 100 |
| Badlands | 64 / 68 | 81 / 86 | 101 / 106 | 63 / 64 |
| Darkness | 64 / 68 | 79 / 86 | 126 / 96 | 110 / 113 |
| Mishima Fortress | 46 / 45 | 38 / 54 | 50 / 66 | 61 / 66 |

The gate opponents were Lei, Kuma, Jin and Heihachi in order. The general boss command list had left Xiaoyu at 22 HP against Kuma and 47 against Jin. Giving the bears a short low strike after the long kick and steering Jin toward individual low punches reduced those differences. Jin's native crouching hit still connects earlier than the T3 grab sequence. The adjusted Fortress approach reached close range sooner. Avoiding a redundant forward input during alignment reduced repeated stepping after a knockdown. The first 400 ticks then contained three damaging hits instead of one. Heihachi's native palm and the standing player's recovery remain distinct from the reference.

These are single runs with matched inputs. The native moves, guard state, hurt regions and random choices can produce different results on another run.

## Changes and limits

* **CPU turns.** The importer reads the per-chapter delay choices, partner holds and attack-string limits. Normal permits 1, 3, 4, 5 and 5 commands respectively. The secondary slot carries movement on alternate ticks, pauses at entry on a hold, and shares attack locks. Continuations require a native attack window followed by recovery, legal spacing and a standing player. TTT2 keeps a single attacker and wake protection. The second Combot still has a smaller attack set.
* **Movement.** The clear corridor uses fitted walk, acceleration and sprint curves. The first lock was at 1,550 versus 1,555. The Fortress opens with 680 units of camera travel. The Doctor opens 2,617 units from the player. Native steps, dashes, collision and turning in a duel can alter spacing. The camera arithmetic, including the boss travel clamp, matched 16,495 one-step transitions across 15 local recordings. Each check began from the recorded state. The TTT2 lens, widescreen limits and independently moving actors can still change the view.
* **Contact power.** On this installation the importer paired 770 attacks across 35 fighters. Of these, 474 change base power. It matches unambiguous command paths, compatible hit height, startup within four ticks and compatible automatic follow-throughs. It checks the live fighter, animation and power before substituting. This is a heuristic. Unmatched attacks keep TTT2 power. Sixteen Crow actions and two Doctor substitutes have source power entries. A private check verified 131 Expanded contact powers and the SLUS damage math for those inputs, including 17 counters, 17 air contacts and two guards. This does not establish when a TTT2 hit should connect.
* **Reactions.** Clean standing left punches now move the root about 722 units over eight steps versus 722–724 in Expanded and roughly 547 previously. The adjustment applies to the tested Xiaoyu, Jun and soldier attacks. The Doctor's 25-power launch moved the player 189 units after one tick, 392 after eight and 1,668 overall in two live tests. Before adjustment it reached 3,430. TTT2 still lands at tick 38 versus 52. The adapter stops on interruption or obstruction. Other juggles, throws, walls, vertical motion and recovery use TTT2 behavior.
* **Defeated enemies.** The script reserves the fallen actor's slot for at least 104 ticks even when the extra actor has to disappear early. In five observed Expanded finishes the gate reopened 104 ticks after the last damaging hit. TTT2 still blocks extra hits on an already defeated actor. Safety handling can hold a stalled native KO longer.

## Reproduce locally

Run the [setup](CLASSIC-FORCE.md) first. Each replay creates a new folder. The reference recorder, original disc data, generated headers, captures and saves stay private. Use the matching local reference and replay directories for the comparison command.

```powershell
python Import-Force.py --check
.\Build.ps1 -TestsOnly
python -B -m unittest discover -s port/tools -p "test_force_*.py"
0..4 | ForEach-Object { .\QA\Smoke.ps1 -Goal Observe -Xiaoyu -Chapter $_ -WithKeys }
0..3 | ForEach-Object { .\QA\Smoke.ps1 -Goal Observe -Xiaoyu -Chapter $_ -GateBoss }
.\QA\Smoke.ps1 -Goal Run -WithKeys -Capture -TimeoutSec 1050
python QA/Compare.py --chapter 3 $fortressReference $fortressReplay
python QA/Compare.py --chapter 2 --gate-boss $gateReference $gateReplay
python QA/Verify.py $campaignReplay --clears 5 --strict
```

The local sampler uses `QA/Reference/5-1` for Backstreets and `QA/Reference/Classic2` for the other starts. In that private folder the held-Right runs are `1-1-clock`, `2-1-clock`, `3-1-clock`, `4-1` and the four folders ending in `-8`. The QA chapter options require diagnostic, scripted Xiaoyu observations. The normal launcher still begins at Backstreets and uses the saved key count for Underground.
