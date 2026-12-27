# Verification

## Classic 31 through 40

The cumulative Windows executable has SHA-256 `9A3AA90ED7499C1475ADE30D9B6474FCCF0200EBBFAF1A041F6BC6DDF4C2137A`. All nine CTest targets and 121 Python tests passed. Import verification matched 770 powers across 35 fighters and all three local headers. The [comparison report](CLASSIC-40.md) gives the full table of results, including regressions.

### Independent observations

- Nine Normal Xiaoyu encounters shared 7,250 ticks with the Expanded and Classic 30 captures. There were no horizontal input mismatches, unexplained HP losses or unassigned contacts on those windows. The two stationary checks used neutral input.
- Across the nine full traces there were 95 incoming contacts, 29 guards and five additional soldier-to-soldier contacts. The five gate traces added 19 incoming contacts. The independent damage calculation using the local US disc agreed on all 119 events. This checks damage at the observed flags and region. It cannot establish that a substitute attack selected the correct region or should have landed.
- The soldier and gate traces contained 1,068 and 655 protected ticks respectively. There was no protected damage or fresh wake attack. Three soldier commands were continuations of missed strings. The draw logs confirmed four fitted limbs on both slots for each rank.
- The Backstreets control probe covered 1,824 sprint units, a nine-tick upward step of 701 units, holding away, unlocking, reacquiring a target and a native jab with the same pinned generation. The verifier checks the held direction. It does not require an enemy strike to land. Separate Darkness Up and Down probes moved 713 and 567 units. Jab and forward jab passed.
- The controlled move probe guarded 305, 376, 3805, 373 and 375. Sweep 364 landed at frame 23 for 18. Jun's X+A stayed paired for 93 ticks and produced one 35-damage event on a 15 HP soldier for 700 points. These probes are separate from ordinary attack choice.

### Campaign and roster

Jun cleared 17 stages on Easy over four consecutive starts. Each run read the previous run's saved settings. All four private executables matched the build hash. The fourth entry into Underground followed three key awards. Both retries were in Badlands. The separate Play profile remained at progress 0 and 72 percent pullback.

| Run | Clears | Retries | Final stage | Score | Life | Saved progress |
|---:|---:|---:|---|---:|---:|---:|
| 1 | 4 | 1 | Fortress | 130,280 | 92 | 1 |
| 2 | 4 | 0 | Fortress | 127,750 | 130 | 2 |
| 3 | 4 | 0 | Fortress | 116,120 | 63 | 3 |
| 4 | 5 | 1 | Underground | 147,540 | 94 | 4 |

Across 84,420 trace ticks, 5,999 were protected. There was no protected damage, fresh attack during wake protection or attack lock violation. Nine of 230 starts were continuations. All 1,238 logged hit events matched the independent damage calculation, including 74 guards, 86 counter flags and 57 airborne flags. Categories can overlap.

Both player and attacker torsos projected into view on all 230 attack starts. Player and locked target were together on 47,288 of 49,648 fight ticks. This measures projection and cannot detect an intervening model obscuring the view.

Jun separately cleared Backstreets on Normal at 19,170 points and 78 HP with no retry. The roster verifier checked the following additional openings, including player and boss IDs, menu input, difficulty, model and first-encounter activity. These are short automated probes. Full clears on the other difficulties and human playtesting are still open.

| Difficulty | Roster step | Player ID | Boss ID | Combat ticks | Attack starts |
|---|---|---:|---:|---:|---:|
| Easy | Up | 49 | 0 | 462 | 3 |
| Normal | Down | 41 | 3 | 459 | 3 |
| Hard | Left | 14 | 15 | 460 | 5 |
| Very Hard | Right | 53 | 11 | 458 | 6 |

### Repeating the new checks

From PowerShell 7.4 or later, run the following commands from the separate worktree. Supply the local FFmpeg path for video and the QA folder printed by Smoke for replay validation.

```powershell
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Chapter 0 -ControlProbe -TimeoutSec 300 -RecordWith $ffmpeg -RecordSeconds 32
.\QA\VerifyControls.ps1 -Chapter 0 -Trace (Join-Path $folder 'gameplay.jsonl')
.\QA\Progression.ps1 -Difficulty Easy -CaptureFinal -RecordFinalWith $ffmpeg -RetryLimit 18 -TimeoutSec 2400
python -B QA/Highlights.py --plan shots40.json --ffmpeg $ffmpeg --out Highlights/Classic-31-40
```

Use the plan format in `QA/Highlights.py`. Plans and recordings are private. A full plan must cover 31 to 40 exactly once in order. Use `--only 37` for a preview. Each chapter and the combined MP4 are silent and use only captured game windows with editorial labels. They demonstrate the cumulative build. The separate folder preserves the earlier reel. An isolated Doctor test appears in Classic 36 and the linked route is featured in Classic 40. The earlier Classic 21 preview reproduced its original SHA-256 using the updated cutter.

The reel has 3,313 frames at 30 fps and 10 seekable chapters. The video checks verify decode, source and chapter hashes, duration, chapter offsets and the absence of audio. The freeze and black-frame scans found no gaps at the configured thresholds. A small extra 60 is visible at the left of the stage-clear panel in the captures. The score and chapter progression checks passed.

## Classic 21 through 30

The cumulative offline executable has SHA-256 `AD318DCDADF16498BB71AEE32204C33ED422F091F1C43FDA9538B13CC4CA29F7`. The build passed all nine CTest targets. All 118 Python tests passed. The importer matched 770 attack powers across 35 fighters and verified the three generated headers against the private Expanded and TU3 installation. The [comparison report](CLASSIC-30.md) separates improvements from regressions.

### Encounters and controls

- Nine Normal Xiaoyu openings shared 7,356 ticks with Classic 20 and the local Expanded reference. All three sets had matching initial health and horizontal input, with no unexplained HP drops or unassigned contacts in those windows. The full new traces included 118 soldier starts, four committed follow-throughs, 101 contacts with the player and six with partners. No new strike or incoming contact occurred in 1,148 protected ticks.
- All four armor profiles appeared on the 181-joint rig. The nine traces contained 128 lateral starts, 48 left and 80 right. Every selected entry matched the live move on the next tick. Host tests check arm transforms on a bent elbow and the original wrist basis and position. The silhouettes are an adaptation on Combot.
- All five gate comparisons used 500 ticks. The full gate logs added 17 contacts. All 124 contacts in the soldier and gate logs matched a separate calculation from the local US executable. This verifies the calculation for the observed powers and hit regions. Timing and region selection still affect which outcomes occur.
- The separate move probe guarded 305, 376, 3805, 373 and 375. Sweep 364 connected at frame 23 for 15. These forced choices are excluded from the ordinary AI statistics. Up and Down in Darkness moved 721 and 570 units in the intended directions. Jab and forward jab passed. Jun's X+A throw stayed paired for 93 ticks, applying a single 35-damage event to a soldier on 15 HP and crediting 700 points.
- The host route matrix covers 63 numeric IDs, four outfit slots, four difficulties and five progress states. These 5,040 simulated routes do not establish live coverage of every selection. The roster probe separately checks actual menu input, active fighters, guest model selection, simulation time, targeting and attack entries.

All four recorded openings passed with 1,845 combat ticks and 17 matched starts. Cell 11 selected a different fighter from the earlier Very Hard run. The verifier checks the committed native selection masks and models as well as the cursor, loaded roster and runtime player. The same verifier passed on the four archived Classic 20 recordings.

| Setting | Roster step | Player ID | Boss ID | Combat ticks | Starts |
|---|---|---:|---:|---:|---:|
| Easy | Up | 49 | 0 | 462 | 3 |
| Normal | Down | 41 | 3 | 458 | 3 |
| Hard | Left | 14 | 15 | 462 | 5 |
| Very Hard | Right | 37 | 0 | 463 | 6 |

Jun cleared Backstreets on Normal with 17,490 points, 62 HP and no retry. All ten attack starts projected both fighters in frame.

### Earned keys and the Doctor

Four linked Jun runs on Easy earned three keys and cleared Underground. No keys were seeded. Each start used the preceding saved profile byte for byte. After the third run a malformed encoder path stopped the fourth launch. Correcting the path and passing the three completed folders to Progression rechecked the earlier clears before launching the last game. All four isolated executable hashes matched. Play retained its own zero progress and 72 percent camera setting.

| Entry keys | Stages cleared | Retries | Ending score | Ending HP | Saved progress |
|---|---:|---:|---:|---:|---:|
| 0 | 4 | 2 | 114,000 | 89 | 1 |
| 1 | 4 | 1 | 122,590 | 130 | 2 |
| 2 | 4 | 0 | 113,820 | 73 | 3 |
| 3 | 5 | 3 | 140,490 | 85 | 4 |

These are 17 stage clears with six retries. Across 97,461 trace ticks, all 1,416 damage events matched the independent calculation. No new attack or incoming hit occurred during 8,782 protected ticks. The 283 starts included 17 committed follow-throughs. The camera projected the player and attacker together at all 283 starts, and the player and locked opponent together on 53,732 of 56,798 sampled ticks. A foreground body can still obscure another actor. The projection counters do not measure occlusion.

### Highlight set

The ten clips and the combined reel were cut from the same executable and use scripted inputs. Classic 24 shows a controlled move test. Classic 25 includes an isolated Doctor opening. Classic 30 begins with the four roster probes and ends with the earned Underground clear. A label marks the feature being demonstrated. The videos are silent and remain private.

### Reproduce the checks

```powershell
python -B Import-Force.py --check
.\Build.ps1 -TestsOnly
python -B -m unittest discover -s port/tools -p "test_force_*.py"
.\QA\Smoke-Moves.ps1 -TimeoutSec 300
.\QA\Smoke.ps1 -Goal Throw -TimeoutSec 300
python -B QA/VerifyThrow.py $throwFolder
.\QA\Smoke.ps1 -Goal Run -Stages 1 -Difficulty Normal -RetryLimit 6 -TimeoutSec 1200
python -B QA/Verify.py $normalFolder --strict --soldiers --allow-retries --clears 1
.\QA\Progression.ps1 -Difficulty Easy -RetryLimit 18 -TimeoutSec 2400 -CaptureFinal
```

For live roster checks use four fresh logs. The script recomputes the executable digest and requires all four to match. The optional `--sha256` argument pins an expected executable.

```powershell
.\QA\Smoke.ps1 -Goal Observe -Difficulty Easy -RosterStep UP -TimeoutSec 300 *> easy.log
.\QA\Smoke.ps1 -Goal Observe -Difficulty Normal -RosterStep DOWN -TimeoutSec 300 *> normal.log
.\QA\Smoke.ps1 -Goal Observe -Difficulty Hard -RosterStep LEFT -TimeoutSec 300 *> hard.log
.\QA\Smoke.ps1 -Goal Observe -Difficulty VeryHard -RosterStep RIGHT -TimeoutSec 300 *> veryhard.log
python -B QA/VerifyRoster.py easy.log normal.log hard.log veryhard.log
```

### Private recordings

Use PowerShell 7.4 or newer on Windows with a local FFmpeg supporting libx264. Recording is optional. It captures only the isolated game client and stores a silent 1280×720 MP4 at 30 fps plus frame timestamps inside its QA folder. The private JPEG spool needs additional disk space until encoding succeeds. A frame can repeat between samples. A successful Smoke pass does not guarantee uninterrupted animation. Check the capture before choosing a cut.

```powershell
$ffmpeg = (Get-Command ffmpeg.exe -CommandType Application).Source
.\QA\Smoke.ps1 -Goal Observe -Chapter 3 -RankPair 2 -Xiaoyu -WithKeys -Sustained -RecordWith $ffmpeg -RecordSeconds 32 -TimeoutSec 300
.\QA\Smoke-Moves.ps1 -RecordWith $ffmpeg -TimeoutSec 300
.\QA\Progression.ps1 -Difficulty Easy -RetryLimit 18 -TimeoutSec 2400 -CaptureFinal -RecordFinalWith $ffmpeg
```

For labeled clips, use Python with Pillow and the Windows Segoe UI fonts. Each shot names its private QA folder relative to the plan, a start and a duration in seconds. A preview can use one entry. For the full reel supply ten entries in order, all from the same build. The game field is unchanged, with labels above and below it.

```json
[
  {
    "version": 22,
    "title": "Coordinated flanking",
    "place": "Mishima Fortress",
    "caption": "Watch the second soldier cross behind the player.",
    "shots": [{"source": "QA/your-run-folder", "start": 6, "duration": 10}]
  }
]
```

```powershell
python -B QA/Highlights.py --ffmpeg $ffmpeg --plan shots.json --only 22
python -B QA/Highlights.py --ffmpeg $ffmpeg --plan shots.json
```

Previews go under `Highlights/Previews`. A full export writes individual clips, a chaptered reel and a private `Highlights/index.json` with source paths, frame counts, build and video hashes. The index can serve as a fresh plan. Keep private QA directories and recordings out of version control.

## Classic 14 through 20

The standalone Windows executable in Play has SHA-256 `51209699AEAF70752908951D039EF22F6709EB30ED84FC215AEDB3F1FD0E9D28`. All nine CTest targets and 118 Python tests passed. The importer rechecked three private headers against Expanded 1.6.0 and the local TU3 install, matching 770 attack powers for 35 fighters. See [gameplay measurements](CLASSIC-20.md) for the side-by-side results, including cases that moved farther from the reference.

### Coverage

- The campaign test iterated 63 numeric fighter IDs, four outfit slots and four difficulties. These 1,008 settings covered five inherited progress states each, 5,040 synthetic routes and 21,168 chapter visits. It checks route selection and fallback, retries, reward state, timer and score carry, CPU waits and partner locks. It does not load fighter models or establish that every ID and outfit is selectable.
- The nine Normal Xiaoyu soldier replays had matching initial health and horizontal input, no unassigned contacts and no unexplained health losses in their shared comparison windows. The complete recordings contained 111 soldier starts, four committed follow-throughs, 99 contacts with the player and nine friendly contacts. No fresh attack or incoming hit began during the 1,038 protected ticks. All five gate replays held Right for 500 ticks. Their complete logs contained another 19 contacts. Damage matched a separate calculation using the local US executable for all 127 events.
- The new gait appeared in the live move table. The nine soldier recordings showed 496 backward walk frames on identified banks, including entry, movement and loop. The move test exercised 305, 376, 3805, 373, 375 and 364 separately. The first five were guarded. The last connected at frame 23 for 18 damage. Forced selections are excluded from the ordinary AI counts.
- Up and Down in Darkness moved 722 and 575 floor units respectively in the intended direction. Standing jab and forward jab passed. Jun's X+A throw kept the two fighters paired for 93 ticks. A single 35-damage event finished a soldier on 15 HP and awarded 700 points.
- The illustrated panels produced 20 distinct renders across five chapters and four states. The loading and clear panels were checked visually. The transition sounds passed mixer tests for timing, voice overlap, reset and saturation. Playback volume has not been assessed by ear.
- The initial Normal Clear attempt lost on wave 15. A fresh one-stage Normal Run used the campaign controller and allowed ordinary retries. Jun cleared Backstreets after one retry with 60 HP and one heal, earning 17,580 points after the tally. The clear took 4,596 ticks. All 21 attack starts across both attempts in that Run kept the player and attacker projected in frame.
- The menu and roster replay selected fighter IDs 49, 41, 14 and 18 on Easy, Normal, Hard and Very Hard respectively. Each test checked the difficulty marker, a change of fighter, arena load and an active encounter. The two hardest settings were tested at the opening only.

### Linked campaign

Four isolated Easy campaigns used Jun. The starting progress was zero. Each subsequent profile inherited the preceding settings byte for byte. Every copy of the executable had the hash above. The independent Play profile retained progress 0 and camera pullback 72.

| Run | Entry → saved | Clears | Retries | Last stage | HP | Score after tally |
|---|---|---:|---:|---|---:|---:|
| 1 | 0 → 1 | 4 | 1 | Fortress | 36 | 105,700 |
| 2 | 1 → 2 | 4 | 1 | Fortress | 104 | 118,330 |
| 3 | 2 → 3 | 4 | 1 | Fortress | 130 | 134,440 |
| 4 | 3 → 4 | 5 | 3 | Underground | 79 | 127,850 |

All 17 stage clears and six retries passed strict checks. The first three runs each retried Badlands once. Run four retried Darkness three times and entered Underground with 117,640 points and full life. The Doctor fight took 1,123 ticks. The captured fight and result both showed the playable arena.

Across 98,290 recorded ticks, 1,432 damage events matched the independent calculation. The trace showed 9,440 protected ticks with no incoming damage or fresh enemy starts. The 296 attack starts included 23 committed follow-throughs. All 296 projected both player and attacker in frame, and there were no live player framing failures. Two projected bodies can still overlap. The checks do not guarantee clear sight of every attack.

### Recheck locally

```powershell
python -B Import-Force.py --check
.\Build.ps1 -TestsOnly
python -B -m unittest discover -s port/tools -p "test_force_*.py"
.\QA\Smoke.ps1 -Goal Run -Stages 1 -Difficulty Normal -RetryLimit 6 -TimeoutSec 1200 -Capture
python -B QA/Verify.py $normalFolder --strict --soldiers --allow-retries --clears 1
.\QA\Smoke-Moves.ps1 -TimeoutSec 240
.\QA\Smoke.ps1 -Goal Throw -TimeoutSec 240
python -B QA/VerifyThrow.py $throwFolder
.\QA\Progression.ps1 -Difficulty Easy -RetryLimit 18 -TimeoutSec 2400 -CaptureFinal
```

Use the separate folder each replay prints. To recheck the same campaign directories in order, pass `-Completed $folders` to Progression. The private QA folders contain the binaries, profiles, captures and detailed logs.

## Classic 8 through 13

The standalone Windows build in Play has SHA-256 `5A864DD18894E60F3F271C5157A62B4445E0BF7F011ABEFFA8FBC03366FD20C4`. The importer verified all three private headers and matched 770 powers for 35 fighters. The nine compiled test targets and 115 Python tests passed. The test profiles, game inputs and generated data stay local.

[Comparison with Expanded](CLASSIC-13.md) covers nine soldier encounters, four gate openings and the Doctor. All measurements below use the same executable. The earlier tests that revealed the wake and arena failures are described separately.

### Play and controls

- Normal Jun cleared Backstreets without a retry. The 4,717 recorded stage ticks ended at 13,960 points after the tally, 35 HP and one heal. The player remained in view. Both the player and the attacker projected inside the view on 12 of 14 attack starts.
- The Hard and Very Hard roster probes selected different fighters and reached the first encounter. They checked the difficulty settings, roster changes and startup. They did not test complete campaigns on those settings.
- Xiaoyu's Up and Down taps in Darkness moved 717 and 575 units respectively in the requested depth direction. Standing and forward jab probes passed. Jun's X+A throw paired the animations for 93 ticks, dealt 35 timed damage to a soldier with 15 HP remaining and awarded 700 points.
- The isolated move probe exercised 305, 376, 3805, 373, 375 and 364. All six reached the live collision query. Five were guarded. The last hit at frame 23 for 18 damage. Forced move probes test motion and contact. They are excluded from ordinary CPU choice statistics.

### Earned key route

The four Easy runs used Jun and ordinary controller inputs. They started at zero progress and earned the three keys, with one reward saved at the end of each run. The fourth crossed from Fortress to Underground with 123,780 points, full life and 60 seconds. Defeating the Doctor saved progress 4. The independent Play profile stayed at 0 with camera pullback 72.

| Run | Entry → saved | Clears | Retries | Last stage | HP | Score after tally |
| ---: | --- | ---: | ---: | --- | ---: | ---: |
| 1 | 0 → 1 | 4 | 1 | Fortress | 84 | 129,640 |
| 2 | 1 → 2 | 4 | 0 | Fortress | 81 | 127,560 |
| 3 | 2 → 3 | 4 | 1 | Fortress | 45 | 118,430 |
| 4 | 3 → 4 | 5 | 0 | Underground | 110 | 137,350 |

Both retries occurred in Fortress. All 17 successful stage clears and both failed attempts passed the strict checks. The saved INI matched the following entry INI byte for byte at all three handoffs. All four executable copies matched the Play build.

Across 81,764 recorded ticks, 7,205 had wake protection. No fresh enemy attack or incoming contact occurred during those protected ticks. The traces include 224 enemy starts, ten of them committed follow-throughs. All 1,187 logged direct contacts matched the local Expanded damage calculation, including 68 guards, 86 counters and 55 airborne contacts. Categories can overlap. This check uses the actual reported power and hit region. It does not test whether the same attack would have connected in Expanded.

The two lost attempts had 315 raw framing flags after KO. The independent torso projection was inside the view for all recorded ticks. Player and attacker projected together on all 224 starts. A separate Normal Backstreets run had two starts with one actor outside view. Direct Doctor captures and the linked clear screen were checked visually.

Nine separate soldier probes produced 7,486 matched ticks across three versions. Each window had equal starting HP and no horizontal input mismatch, lost HP without a contact or unassigned player contact. Across their complete traces 92 contacts with the player and three contacts between soldiers matched the reference damage calculation. All 106 enemy starts used direct native entries. The five separate gate and Doctor openings recorded 17 contacts, all matching the calculation, with no incoming hit or new attack in 547 protected ticks.

### Issues caught during testing

- An earlier run completed all four chapters but failed verification. A soldier's automatic running attack dealt 10 damage 63 ticks after the first soldier launched the player. No fresh CPU command was necessary. Both incoming contact paths now respect wake protection. The player can attack during recovery. The verifier still rejects incoming contact or fresh enemy input while protected.
- The previous Underground arena obscured both fighters in captures even though their projected torsos were in view. Fallen Garden now hosts Underground as well as Darkness. The fifth encounter has its own chapter index, clock and opponent. A direct replay confirmed a visible floor and both fighters. Captures and projection statistics answer different questions.
- A confirmation press was missed after a tally during a development run. The replay now waits for another 180 live ticks at the same completed tally before pressing A again. It leaves a frozen loading trace alone.

### Repeating the checks

Use PowerShell 7.4 and your local game files. Run the importer before compiling if upgrading from Classic 7. The first command assumes local headers are present.

```powershell
python -B Import-Force.py --check
.\Build.ps1
python -B -m unittest discover -s port/tools -p "test_force_*.py"
.\QA\Progression.ps1 -Difficulty Easy -RetryLimit 18 -TimeoutSec 2400 -CaptureFinal
.\QA\Smoke-Moves.ps1
.\QA\Smoke.ps1 -Goal Throw -TimeoutSec 240
python -B QA/VerifyThrow.py $throwFolder
```

For a repeat audit, pass four completed QA directories in order to `QA/Progression.ps1 -Completed $folders`. Each directory contains a copy of the executable used. The verifier requires identical SHA-256 values. Only use `-AllowMixedBuilds` to examine four completed historical runs. This also allows the old Underground arena. A separate `Smoke.ps1 -ResumeFrom` migration test may opt into `-AllowBuildChange`. The standard run starts with no keys, copies only the preceding earned settings and uses no progression override.

## Classic 7

The standalone Play executable has SHA-256 `6D463CD1CD9E40DBF6D17EA9A91D30B8E57A20CF9EDF01D69ED8B6759A21D137`. Two earlier Classic 7 builds used `EF9C9D1B67DFE09B1332137C1EF2584B21CEC4906BDE64365AB851394F1C322D` and `E43791D170200891CFCF6F7E5E1EA4D6E17F15951152D3CAFA1FF7412D8A64DC`. All three passed all nine CTest targets. All 109 Python tests passed. Import-Force.py --check reproduced the three private headers and verified 770 attack powers across 35 fighters against the local files.

[Classic 7](CLASSIC-7.md) compares nine Normal Xiaoyu observations with Expanded 1.6.0 and Classic 6 at 9963970. The final adjustment allows an entering rank-zero Fortress partner to keep closing while the lead is in a string against a moving player. The final build also stops a held sidestep from carrying that partner into the wall and skips the orbit calculation at exactly zero separation. Both opening Fortress observations used the final executable. Badlands and the Jun run used the EF9C9D1B build. Backstreets, the three Darkness observations and the two higher-ranked Fortress pairs used E43791D1. The last movement changes target the opening Fortress pair.

The nine common windows cover 7,327 ticks. Each comparison reported zero horizontal input mismatches, zero unassigned player contacts and zero unexplained player HP losses. Across the complete Classic 7 traces, 108 soldier commands used verified native clips, 74 by the lead and 34 by the partner. Three were committed missed follow-ups. No new attack started and no player damage was recorded during 630 wake-protected ticks. No turn, chain limit, partner lock or clip checks failed. The player torso projected into the frame on all 9,234 trace ticks. Projection alone cannot detect occlusion.

The local damage routine agreed with all 103 contacts checked in Expanded, all 95 in the nine Classic 7 traces and all 52 in the separate Jun clear. This checks calculation given the contact inputs. A different hit region or guard result can still change damage. The Classic 7 observations included three soldier-on-soldier contacts and no player attacks. The score audit found no discrepancy over 8,880 active observation ticks and 4,342 active Jun ticks.

Jun cleared Backstreets on Normal without retries, finishing with 86 HP, one heal and 20,700 points after the tally. Strict verification passed over 4,478 stage ticks with no framing misses. The separate Play profile still shows zero progress. The linked campaign, Doctor, alternate fighters and difficulty checks under Classic 6 are historical results. They were not all repeated for Classic 7.

## Classic 6

The separate Play executable has SHA-256 `B2FAED0698A2F586872114AB701AF8DBF5D2FFED546076FD8CED68CFBE2651FD`. Play progress stayed at zero. Nine CTest targets and 104 Python tests passed. The importer reproduced all three private headers from the local Expanded 1.6.0 and TU3 files. It matched 770 attack powers across 35 fighters and checked 18 soldier clips.

### Campaign from a fresh save

The following four Jun campaigns used controller input in isolated QA profiles. Each successful run supplied the next run's initial INI, verified byte for byte. Only the first run began with zero keys. The final run reached Underground through the normal stage transitions. None used an encounter shortcut or a seeded key. The difficulty change separated Normal play from the longer persistence check.

| Start → saved progress | Difficulty | Build prefix | Stages cleared | Retries | Final points | HP |
| --- | --- | --- | ---: | ---: | ---: | ---: |
| 0 → 1 | Normal | `920D85AD` | 4 | 5 | 99,610 | 21 |
| 1 → 2 | Easy | `8B78DCAB` | 4 | 0 | 117,710 | 49 |
| 2 → 3 | Easy | `69FFB411` | 4 | 1 | 117,200 | 51 |
| 3 → 4 | Easy | `B2FAED06` | 5 | 1 | 133,500 | 118 |

The four builds share the same save format. The first three preceded the final knockdown and follow-through changes. The first also predates the upright Doctor damage adjustment. Earlier runs used the same stage scripts, clocks and reward rules. A separate three-key launch selected Normal when Easy was requested. The harness rejected it before the first fight. After a longer pause for the difficulty menu the fresh launch confirmed Easy. One full-route attempt then exhausted six retries in Darkness. The controller treated Jun's airborne 3+4 motion as a knockdown. The revised controller distinguishes airborne attacks from falls and tries to intercept a rush. The final replay allowed up to 18 retries. That change affects the QA inputs only. The failed attempt is excluded from the completed sequence.

The first run needed five Fortress retries. The third needed one in Badlands. The final run needed one retry in Darkness. Each used Back+A after defeat. The verifier requires the original stage score, clock, scroll, script cursor and full life on retry. Failed attempts cannot award keys. The campaign check covers stage order, gate waits, boss identities and HP, continuity of simulation ticks during play, KO slot timing, soldier starts and hit entries, partner locks, health, score changes, time carry and the results tally. It checks the one successful reward against both the live log and saved INI. A render diagnostic shared a line with the first key's save message. The log reader now recognizes complete tags on those lines.

Across the four linked runs, all 1,512 logged contacts matched the local Expanded damage calculation, including 61 guards, 142 counters and 67 airborne contacts. These categories can overlap. The 102,303 recorded simulation ticks included 5,780 protected ticks with no incoming contact or fresh attack. Two already committed follow-throughs played during falls on the final run. All 983 raw live-body framing flags were after KO and the independent torso projection stayed on screen throughout. The final route cleared Fortress at 119,430 points and 102 HP, entered Underground with 130 HP and 3,600 clock ticks, then saved completion at progress 4. The private Play profile was unchanged.

### Matched observations

See [Classic 6](CLASSIC-6.md) for timings, reactions and differences from Expanded. All nine sustained soldier observations used the final build. Across 7,744 shared comparison ticks the horizontal inputs and starting lead HP matched. The separate full logs include 8,966 simulation ticks and 110 direct soldier starts, 80 by the lead and 30 by the partner. Every start matched the selected TU3 entry, slot, turn, rank, chain limit and timing checks.

The nine observations had 1,013 protected ticks, three marked missed continuations and zero fresh attacks or incoming contacts during protection. All 59 raw live-body framing flags occurred after KO. The independent projection check found zero misses. The local Expanded damage routine agreed with all 103 source contacts and 102 Classic contacts in these files. This checks the damage computed from each contact. It cannot establish equivalent collision geometry or attack selection.

Four additional gate observations and the Doctor used the same final executable. They matched all 2,000 horizontal input samples, starting ranges and initial boss life against the Classic 2 Expanded recordings. All 18 Classic contact calculations matched the local reference routine. The full five logs contained 2,568 ticks, 420 protected ticks and no failed torso projections or contacts during protection.

The six-move test ran on `0E4B016B`. It included a real native query on every measured clip, five guards and one sweep hit. The final build has the same six clip entries. An earlier test exposed that a jumping soldier could lose its attack before landing. The verifier now checks identity, ownership through startup, hit window, actual pose sequence and re-entry. The opt-in fixture selects moves and gets the player back up. It is isolated from the normal campaign and observation scripts.

A Jun throw on `CD9B5100` used X+A and played 93 paired ticks. At tick 1,792 a timed 35 damage removed the victim's remaining 15 HP. The score increased by 700 exactly once. This verifies one throw and the score handling on overkill. The synthetic checks also reject an unrelated animation, invalid input and duplicate points.

Three isolated Backstreets openings on `8B78DCAB` selected fighter 14 versus boss 15 on Easy, fighter 5 versus boss 9 on Hard and fighter 7 versus boss 2 on Very Hard. These checked roster navigation, difficulty and the opening encounter. Only Jun was tested over full campaigns. Two earlier diagnostic launches failed during concurrent graphics work and are excluded from the comparisons.

### Repeat the tests

```powershell
python -B Import-Force.py "C:\Games\tekken3-expanded-1.6.0" --check
.\Build.ps1 -TestsOnly
python -B -m unittest discover -s port/tools -p "test_force_*.py"
.\QA\Progression.ps1 -Difficulty Easy -RetryLimit 18
```

Use a built copy of Classic Force and the local game files. [Build and controls](CLASSIC-FORCE.md) and [comparison commands](CLASSIC-6.md) describe the required inputs. The QA folders and generated headers stay private.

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
