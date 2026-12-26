# Verification

## Classic 5

The separate Play executable has SHA-256 `32BD5B8138111472441D1A26F4C3F26D15771B0594261AC68E1BDAC3C8F982E1`. The play profile stayed at progress 0. All nine CTest targets and 87 Python tests passed. The importer reproduced three private headers, verified 770 attack powers for 35 fighters and checked 18 distinct soldier clips. New tests cover local and shared animation banks, invalid frame counts, the two-part kick, move selection, turn decisions, range and recovery. The sustained report has tests for command edges, simultaneous inputs, partial windows, contacts and KO limits.

### Matched inputs and build coverage

See [the nine sustained comparisons](CLASSIC-5.md). Each recording used Xiaoyu on Normal. The first four fights, three later pairs and two neutral-input observations gave 7,756 shared ticks. Horizontal input and starting lead HP matched for every comparison. Six of the comparisons also include newly recorded Classic 4 runs. The full scripts, game files and recordings remain private.

Backstreets, Darkness and Fortress openings used the final build `32BD5B81`. The other six runs used `0946D27E`. The only gameplay change between those builds extends the retreat of a solo Backstreets lead during action 3812. The Fortress partner's mid and kick started at 213 and 255 in an earlier run and 214 and 256 in the final replay. An initial concurrent Darkness launch closed before gameplay. In a later run the 60-second wall-clock input expired five ticks before the comparison ended. Both were excluded. A fresh Darkness capture matched through tick 750. Sustained mode now holds input through the configured timeout. The final Fortress observation used that change.

### Full observation logs

The nine selected logs contain 111 soldier starts, 78 by the lead and 33 by the partner. All used verified entries with the expected slot, rank, action and turn owner. Each stayed inside the chain limit and respected the partner delay and player wake protection. Twelve distinct actions occurred. The five newly added clips passed import and unit checks but did not appear in these nine live runs. A separate calculation from the supported Expanded executable reproduced damage for all 103 reference contacts and 100 Classic contacts. This checks the arithmetic for each recorded event. Differences in contact, hit region, guard, move and timing still affect remaining HP.

Of 121 logged capsule queries with a usable physical and visible pose, 25 were rejected by the additional bounds, 24 for action 3812 and one for 295. Those are individual frame queries. A rejected query might also have missed in the native collision test. The mid boundary was exercised in unit tests.

The observation logs flagged 45 ticks with the player outside the camera check, including 2 in Badlands, 15 in Darkness, 14 in Fortress, 4 in the later Darkness pair and 10 in the Fortress rank 2 pair. A passing observation confirms capture, including defeat. A full campaign, strict camera pass, key progression, gate bosses and Doctor were not verified on Classic 5.

## Classic 4

The separate Play executable has SHA-256 `AE2B63C49B3A18C898FE10DBCB9AD6364968E942EF7F1BC352BE06E1845FC058`. All nine CTest targets and 77 Python tests passed. The importer reproduced all three private headers and verified 770 player attack powers for 35 fighters. The 13 soldier actions have distinct native entries. The new pressure tests exercise turn handoff, frame bounds, clock reloads, approach angles, link timing and interruptions. The play profile remained at progress 0.

### Matched inputs

See [the Classic 4 comparison](CLASSIC-4.md). Xiaoyu held Right for the first 400 playable ticks of each Normal encounter. Backstreets, Badlands and the later rank 3 pair in Darkness used `A18B4F01`. No soldier used the long kick in those replays. The Fortress opening used `7C9E0B58`. The only subsequent gameplay change prevents chaining from the long kick, which neither soldier used in this opening. The Darkness opening and both later Fortress pairs used the final build `AE2B63C4`. The rank fixtures check scroll, rank and occupants before measuring. One concurrent rank 3 launch exited with code 6 after a graphics fence wait failed during startup. A solo retry on `7A646707` passed.

All seven observation runs passed and produced pressure reports. Each pair had 400 matching Right inputs and identical lead HP at the start. Across the full observation logs, all 40 attacks used checked entries with the correct rank and owning soldier, 29 on the lead and 11 on the partner. Each stayed within the string limit and respected the partner delay and player wake protection. No player framing failures appeared in these isolated checks. The later Fortress rank 3 replay confirmed damage from low kick 3808. Direct validation of a move in the importer does not establish a damaging contact for every choice.

### Continuous campaign on an earlier build

Jun started a Normal run with three saved keys on `415AA423`, before the final handoff and move choice changes. She cleared three stages and lost to Heihachi in the Fortress. The campaign check with `--clears 3 --soldiers` passed. **Strict verification failed.** The player framing check flagged two ticks in Badlands and 21 in Darkness while Jun was down. The failed Fortress encounter had another 26 flagged ticks during the boss fight, including the defeat. These are torso visibility flags in the simulation trace. The strict check remains enabled.

| Stage | End score | HP | Ticks | Heals | Outside view |
| --- | ---: | ---: | ---: | ---: | ---: |
| Backstreets | 14,600 | 27 | 5,119 | 1 | 0 |
| Badlands | 39,590 | 45 | 6,137 | 3 | 2 |
| Darkness | 69,570 | 40 | 4,438 | 1 | 21 |

Across the entire attempt, including the defeat, the lead issued 37 attacks and the partner 24. An independent check of all 61 commands found the expected actor, owner, rank and native entry, with no duplicate starts, protected wake-up attacks, partner lock violations or strings over the stage limit. Eleven choices were issued. The running kick (305) produced eight damaging hits, and low kick 355 produced two. The private damage calculation agreed on all 310 contacts, including 14 guards, 38 counters and 14 airborne contacts. The score check agreed on 20,548 sampled ticks. These checks use observed contacts and do not test whether each contact should have occurred.

A complete campaign on the final executable, uninterrupted key progression from zero, other difficulties and roster-wide behavior remain unverified. No new continuous Doctor encounter was reached in this pass.

## Classic 3

The standalone executable has SHA-256 `6CA8C8ACAD93D9A6A25225B9F8DC169CC13492912D4E87E50184CC4C04C75CC0`. All eight CTest targets and 77 Python tests passed. The importer reproduced all three private headers, including 770 player attack power matches and ten soldier choices. The play profile stayed at progress 0. See [the comparison](CLASSIC-3.md) for timing and motion measurements.

### Continuous campaign

Three isolated Normal runs used Jun with three saved keys. The first lost to the Darkness boss. In the second, repeated controller attacks prevented a neutral frame after a KO and Jun lost in Backstreets. The replay controller now waits to reacquire a target. The third run used build `61DB6359` and reached the Fortress boss. Heihachi defeated Jun. The results below cover only consecutive clears that passed `QA/Verify.py --clears 3 --strict --soldiers`.

| Stage | End score | HP | Ticks | Heals | Outside view |
| --- | ---: | ---: | ---: | ---: | ---: |
| Backstreets | 21,350 | 104 | 4,164 | 1 | 0 |
| Badlands | 47,940 | 28 | 6,385 | 1 | 0 |
| Darkness | 78,480 | 63 | 3,561 | 0 | 0 |

Across this attempt, including the defeat, 27 attacks used the primary soldier and 12 used the extra soldier. All ten supported choices were issued and none fell back. Actions 355 and 3808 lacked a confirmed damaging contact. The private reference calculation matched 263 contacts, including seven guards, 19 counters and six airborne hits. The score check found no discrepancy in 18,196 measured ticks. The comparison uses live contact inputs, so it can detect arithmetic errors but cannot establish identical hitboxes.

### Isolated checks

After the campaign build, the boss fall adjustment and the mid and low stagger adjustments were exercised in targeted Xiaoyu replays. The comparison table identifies the specific build for each recording. Build `0796D5F1` was tested in Badlands, the Fortress opening, the Badlands gate and Underground. A further change allows the rear soldier to yield to a ready, aligned partner when blocked. The last build was tested in the Darkness and Fortress openings. Two early vertical tap tests lost the brief input during startup. Moving the tap past the initial load allowed both directions to be checked. A continuous five-stage clear on this build, earning keys from zero, other difficulties and full roster coverage remain open.

## Classic 2

[The Classic 2 comparison](CLASSIC-2.md) covers the openings and gate fights. The launcher uses the build with SHA-256 `8D6ACDF9DAFEF92DDA128EF05ED2C7C40A7789E56B88A004F738FF2CA1A93683`. All seven CTest targets and 77 Python tests passed. The importer reproduced all three private headers. The play profile remained at progress 0.

Jun completed Normal in a separate QA profile starting with three keys. The first attempt lost in Badlands. The revised controller replay uses Jun's neutral 3+4 more often against close groups. It cleared all five stages in one run, earned progress 4 and left the play profile untouched.

| Stage | Boss | Score after tally | HP | Ticks | Heals |
| --- | --- | ---: | ---: | ---: | ---: |
| Backstreets | Wang | 18,220 | 81 | 4,033 | 1 |
| Badlands | Kazuya | 41,330 | 27 | 5,989 | 1 |
| Darkness | Hwoarang | 74,300 | 77 | 3,888 | 0 |
| Mishima Fortress | Heihachi | 115,470 | 109 | 4,398 | 0 |
| Underground | Dr. Bosconovitch | 129,580 | 118 | 1,152 | 0 |

The strict verifier passed all five stages in `QA/20261226-123442-CF089c0fd9`. Across 19,460 simulation ticks it found no missing samples within stages or player torso outside the safe view. It checked attack ownership, chain limits, held CPU inputs, slot reuse, camera pitch, life, score, clock carry, result bonuses and the saved completion flag. All 270 contacts matched the local SLUS calculation using the observed powers, regions and flags. Combat scoring matched on all 18,685 active ticks. This arithmetic check cannot detect a wrongly selected move or power.

**Build scope.** The complete run and five Xiaoyu opening observations used build `24316F9F` (hash prefix). The subsequent build `CB428145` kept a committed attack's power through an airborne target transition. The two-stage Jun run `QA/20261226-124043-CF4f0664b1` passed strict verification on that build, with 129 contacts and 9,898 scoring ticks checked. Build `50009A43` adjusted the bear, Jin and Heihachi gate choices and the Fortress boss approach. The affected gate fights were retested separately. The last change affected only Heihachi's close movement. In `QA/20261226-124944-CF58388fc1`, his second attack input arrived at tick 210 instead of 444 and the trace showed no stalled turn. All three hits in that replay passed the independent damage check. A full campaign on the last executable, earning all three keys from zero, all difficulties and every roster pairing remain unverified.

## Earlier gameplay parity build at 8acaad7

The [comparison with Expanded](PARITY.md) covers the live controller inputs, AI timings and remaining differences. The branch launcher and the completed run in QA/20261226-111705-CFe9abd2e7 both used executable SHA-256 `C5D15BFF11A01D06E3025F00A22EF10524EC8B7FEAC4A223DD70E9952E8626D8`. Only test and documentation files changed after that runtime build.

The importer verified all three private headers. All six CTest targets passed, including the new enemy AI and damage tests. The 73 Python tooling tests passed.

### Live five-stage run

Jun Kazama, Normal difficulty, three initial keys on a private QA profile. The controller replay ran for 504 seconds and saved completion as progress 4. It played all five stages. The Play folder remained at progress 0.

| Stage | Boss | Result score | Remaining HP | Ticks | Outside view |
| --- | --- | ---: | ---: | ---: | ---: |
| Backstreets | Wang | 17,480 | 56 | 4,507 | 0 |
| Badlands | Kazuya | 45,530 | 83 | 5,897 | 0 |
| Darkness | Hwoarang | 82,130 | 124 | 4,233 | 0 |
| Mishima Fortress | Heihachi | 121,540 | 98 | 4,264 | 0 |
| Underground | Dr. Bosconovitch | 135,590 | 115 | 1,242 | 0 |

The strict verifier checked 20,143 simulation ticks across these fights and tallies. It found no gaps within a stage and no sampled player torso outside the safe view. The camera checks include pitch interpolation and locked sections. A torso sample cannot establish full visibility of enemies, limbs and effects.

For all 371 recorded contacts, the damage agreed with the locally evaluated SLUS routine for the same power, region and flags. These included four guarded contacts, 26 counters and 11 air flags. The combat score matched the recorded awards on 19,390 fight and advance ticks. Result bonuses were checked separately. No timed throw credit appeared in this run, so its coverage is from the host test.

The direct Expanded recordings cover Backstreets with Xiaoyu. Other chapters use original tables and code analysis. Full roster coverage, all difficulties, three successive earned keys on the tuned build and a prolonged manual playtest remain open.

## Earlier build at cb7e21a

This is a local adaptation of the supplied Tekken 3 Expanded 1.6.0 mode. It has been tested in the TTT2 engine. There is no frame-by-frame equivalence claim.

### Original Windows build

The original test of the [launcher](Play-Classic-Force.cmd) used `Play\ClassicForce.exe` with SHA-256 `DCC59E4A73410EC57950CB89A70C8058B43F22A9A695B6CB6A81C7C2ED4ECAAF`. The executable in Build, the play copy and the clean-profile test copy had the same hash. Rebuild hashes may vary. Traces, screenshots, profiles and binaries stay local. The build uses the existing compiled PPC library for the unchanged game code. All modified runtime sources are compiled in this directory.

* The [importer](Import-Force.py) reproduced the original two headers from the supplied disc and Expanded files. It checks the expected US disc and executable hashes.
* All four original CTest programs passed. The controls suite checks target switching, manual pins and gestures. The camera suite exercises projection, motion and collision helpers. The campaign suite simulates five runs including three key awards, the secret route and a post-completion route. It checks KO clocks, waits, pickup boundaries, results, retries and timeouts. The [route checks](port/tools/test_classic_force.cpp) cover 59 fighter IDs, four outfit indices and all five chapters. They validate the range of the selected fighter and outfit. The installed game table includes outfits 0 and 1 for all 59 fighters. The sound suite checks all seven mono clips, stereo mixing, reset and timing.
* The inherited Python tooling suite passed all 73 tests. Those tests exercise the original diagnostic helpers. The Classic playthrough checks below use the separate [trace verifier](QA/Verify.py).

### Original live playthroughs

Controller replay used Jun Kazama on Normal. The game loaded each native arena and fighter, played the fights, handled damage and awarded results. The replay sends button input based on the live state. It does not write HP, set the clock, skip fights or edit the player profile.

### Initial Classic Force build, fresh profile

Jun completed all four stages on Normal. The QA profile saved the first key. The separate play profile started with no keys. The strict verifier found no gaps within the four stage traces and no missed framing checks across 17,819 gameplay ticks.

| Stage | Boss | Entry score | Result score | HP left | Ticks | Outside view |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| Backstreets | Wang Jinrei | 0 | 22,900 | 130 | 3,773 | 0 |
| Badlands | Kazuya Mishima | 22,900 | 53,300 | 121 | 5,481 | 0 |
| Darkness | Hwoarang | 53,300 | 88,550 | 121 | 3,750 | 0 |
| Mishima Fortress | Heihachi Mishima | 88,550 | 127,450 | 110 | 4,815 | 0 |

On tick 3,966 in Backstreets the chicken pickup restored life from 120 to the cap of 130. The Fortress result included 20,000 stage points and 11,000 points for remaining life.

The framing test projects a point on the player's torso into the safe view. It is a useful indicator of lost framing, and cannot prove visibility of every limb, enemy or effect.

### Three-key route

The earlier three-key QA profile began at three keys, cleared the four stages, loaded the Underground challenge, defeated the 250 HP Doctor and stored completion as progress 4. The test ended during the Doctor's result animation. Its last recorded score of 132,100 precedes the life tally. This run used the earlier build before the last screen-edge adjustment and seven audio cues. Host tests also covered the secret-route logic.

In that earlier replay, the torso check missed 146 samples in Backstreets, 61 in Badlands, 114 in Darkness and 103 in the Fortress. Native movement could override the first boundary pass. The initial released build applied the same limits when committing both movement and the visible fighter position.

## Repeating the original checks

Run from the ClassicForce folder in PowerShell 7.4 or later on this PC. Complete [the setup](CLASSIC-FORCE.md) first. Substitute the actual QA folders printed by your runs for the example paths below.

```powershell
$python = 'python'
& $python Import-Force.py --check
.\Build.ps1 -TestsOnly
& $python -B -m unittest discover -s port/tools -p "test_force_*.py"
.\Build.ps1
& $python QA/Verify.py QA/20261226-101424-CF54d97195 --clears 4 --strict
& $python QA/Verify.py QA/20261226-100650-CFc390bbd5 --clears 5
```

`Build.ps1 -RecompilePpc` also rebuilds the generated game library. The default base path is `C:\Codex\M12-New-PC`. Pass `-Base` for another complete local toolchain and dependencies folder.

For a new game test, run one command at a time. Each creates a fresh folder under QA with its own executable, settings, local profile, input queue, log, screenshots and per-tick gameplay trace.

```powershell
.\QA\Smoke.ps1 -Goal Transfer -TimeoutSec 260 -Capture
.\QA\Smoke.ps1 -Goal Run -Stages 4 -TimeoutSec 900 -Capture
.\QA\Smoke.ps1 -Goal Run -WithKeys -TimeoutSec 900 -Capture
```

For the initial four-stage QA run, the verifier checks the stage sequence, gate cursors, allowed slots, boss life, score and timer transfers, health bounds, pickup healing, results and first key. Timing and KO counts vary with play. Full-character coverage, every difficulty, long manual controller sessions and perceptual audio comparison remain unverified.
