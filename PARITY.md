# Initial gameplay comparison with Tekken 3 Expanded 1.6.0

This page records the earlier Backstreets build. See [Classic 2](CLASSIC-2.md) for the current comparisons across all four chapters and the Doctor encounter.

The tests use the US SLUS-00402 disc and the local Expanded build. The reference harness recompiled the frontend with a controller replay and a sampler at vertical blank, then linked the installed game objects. It ran headless with separate settings and memory cards disabled. No game logic, fighter stats or health were edited. The TTT2 replay uses the same fighter and difficulty for the opening comparison and records gameplay ticks in an isolated offline session.

## Backstreets on Normal

Xiaoyu held Right for the opening walk and the first 400 ticks after the soldier appeared. Travel time is counted from movement onset. Other timings start on the spawn tick. The initial port used a fixed 24-unit stride. The updated walk averages 30.5 units per simulation tick. Running in the GO sections uses 96 units per tick, based on Expanded's double-tap burst. TTT2 retains native dashes in fights.

| Measurement | Expanded | Classic Force |
| --- | ---: | ---: |
| Walk to first gate, ticks | 53 | 54 |
| Camera offset at first lock | 1,555 | 1,555 |
| First separation under 1,536 units | 37 | 35 |
| Initial attack delay expires | 84 | 83 |
| First three CPU commands | 97, 208, 354 | 95, 209, 339 |
| First three damaging hits | 112, 223, 369 | 105, 219, 356 |
| HP lost to those hits | 14, 14, 18 | 18, 10, 23 |
| Player HP after 400 ticks | 84 | 79 |

The average absolute command timing difference was six ticks for these three attacks. The actors selected different attacks and their hands and feet struck different volumes. This test measures one encounter. It cannot establish identical pacing across the roster.

In another run, Xiaoyu held Right for 55 ticks, released it and repeatedly used left punch. The first 15 HP soldier took four jabs in each game for 160 points at KO. Expanded gave the soldier more opportunities to interrupt those jabs. Expanded recorded 5, 3, 5 and 6 damage before the last hit was capped by remaining life. Classic Force recorded 3, 5, 5 and 4. The soldier hit Xiaoyu twice in Expanded and did not land a hit during this TTT2 sequence. The TTT2 soldier also stopped taking hits after KO. Expanded awarded another 40 points for hitting the falling body. Starting punches during the approach produced a different result in Expanded, including a counter and a three-hit knockout. The scripts reproduce the input pattern. Expanded schedules buttons by vertical blank, while TTT2 queues them in milliseconds.

With the forward punch, the first soldier fell in three hits for 150 points in both games. Expanded recorded 6, 7 and 5 damage. TTT2 recorded 6, 5 and 4. TTT2 connected all three punches earlier. The original gate reopened 104 ticks after a finishing blow in three observations. The TTT2 knockdown and removal path took 102 ticks in the opening tests.

## Enemy behavior

[Import-Force.py](Import-Force.py) reads the chapter mapping, CPU delay choices, partner restrictions and range classes from the local overlay and executable. The three generated headers stay private. The chapter indices are 0, 3, 4, 5 and 5. Easy, Normal and Hard use separate rows. The additional Very Hard setting uses the Hard row with shorter anticipation and faster close movement.

* SLUS 800595D0 initializes a clock per CPU slot. 80058958 reloads one of four delays after a command and applies the partner lock and input hold. The slots retain their clocks when replacements arrive.
* 80059B58 and 80059EE0 govern alternate secondary decisions and faster countdown at close range. The port uses a sub-715-unit separation as a proxy for contact pressure. TTT2 body sweeps can remain blocked while standing still. 8005E284 supplies the off-target suppression threshold.
* The two-burst approach follows the observed Crow turn, acceleration, brake and second dash. TTT2 uses independent steering and a single attack owner. The second Combot has a smaller native command set. Bosses retain native attacks. The random choices and TTT2 startup, wake-up safety, recovery and pushback can differ.

## Hit resolution

SLUS 80044BD8 and 80045038 supply the integer modifier order and fourteen body-region multipliers. [The contact adapter](port/src/runtime/kernel/classic_damage_hook.inl) runs before TTT2 totals the two contact records. The five observed soldier actions map to base powers 8, 14, 18, 16 and 20. The local Expanded combat packs supply Xiaoyu's standing and forward left punch and Jun's standing left punch when installed. All other player moves retain TTT2 base powers.

Raw power earns ten points per unit, including confirmed blocked and finishing contacts. Positive timed effects earn twenty per unit. Unclassified HP loss has a fallback, with a per-actor guard against duplicate credit. TTT2's native hit detection, throw reactions, critical flags, juggle state and immunity after KO can change the outcome. The port does not manufacture the original random critical flag.

An independent check evaluated the local SLUS damage routine on 55 observed Expanded contacts, including counters, guards and airborne hits. All 55 matched. The check compares arithmetic on the supplied inputs. It does not decide whether an attack should connect.

## Camera

[CameraTrack](port/src/runtime/kernel/classic_camera.h) applies the Force overlay's integer projection, pitch target band and smoothing, one-way pan, horizontal locks and boss follow zone. It preserves a crossing past the final gate. The foreground slope and bank apply to Mishima Fortress. The original soldier limit is 4,200 units on either side after entry.

The compiled controller reproduced the next scroll, pitch and pitch goal for all 11,931 sampled transitions across nine Backstreets inputs. Each comparison started with the prior Expanded state. There were 535 pitch changes during horizontal locks. The earlier implementation held its pitch constant. The headless reference used the standard 4:3 viewport. Classic Force keeps the 915-unit side extensions from Expanded's widescreen mod. The TTT2 lens uses a calibrated eye height and an additional 3.5% pullback in the Fortress. A separate test checked 1,116 settled torso positions across the movement walls. This does not test occlusion, limbs or effects.

## Rechecking locally

Use [the branch setup](CLASSIC-FORCE.md) and PowerShell 7.4 or later. Each replay creates a new directory under QA. Supply those folders to the comparison and campaign verifiers. The example reference folder contains this PC's private held-Right sample. Generated data, recordings, captures, profiles and executables remain outside Git.

```powershell
python Import-Force.py --check
.\Build.ps1 -TestsOnly
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -Capture
.\QA\Smoke.ps1 -Goal Jab -Xiaoyu -Capture
.\QA\Smoke.ps1 -Goal ForwardJab -Xiaoyu
.\QA\Smoke.ps1 -Goal Run -WithKeys -TimeoutSec 1050 -Capture
```

For this machine's local reference check, the private sampler, compiler response files and tapes live in `QA/Reference`. The local `compile.py` builds a separate headless copy using the installed toolchain. From that directory, `python many.py 5-1-new` records a new held-Right run in a fresh folder after compilation. Return to the branch root to compare. The figures above come from the original recordings. Use the final candidate folders below only on the measurement PC. The launchable branch copy uses its own clean Play profile.

```powershell
python QA/Compare.py QA/Reference/5-1 QA/20261226-111725-CF4e662e76
python QA/Reference/compare_camera.py
python QA/Reference/check_classic_damage.py QA/Reference/5-1 QA/20261226-111725-CF4e662e76 QA/20261226-112530-CF4e78513f QA/20261226-112241-CF60873317 QA/20261226-111705-CFe9abd2e7
python QA/Verify.py QA/20261226-111705-CFe9abd2e7 --clears 5 --strict
```

See [verification](VERIFICATION.md) for the full campaign and remaining test gaps.
