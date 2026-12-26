# Classic 5 soldier combat

[Play Classic Force](CLASSIC-FORCE.md) · [Verification](VERIFICATION.md) · [Classic 4](CLASSIC-4.md)

## Direct comparison with Tekken 3 Expanded 1.6.0

The comparison uses Xiaoyu on Normal. Seven recordings hold Right, including the four opening fights and three pairs from later in the stage scripts. Two leave the stick neutral in Darkness and Fortress so the player can guard. Each run starts with a fresh QA profile. The later pairs start at their script positions.

Each row shows **Expanded / Classic 4 / Classic 5**. A dash means no recording or no observed command. The six Classic 4 recordings here were made specifically for this longer comparison. The earlier 400-tick samples can differ by a few ticks. Each row uses the shortest common window from the first soldier through the first player KO, capped at 1,100 simulation ticks. The horizontal input and lead soldier's starting HP matched across each comparison.

### Attacks and handoffs

A command is a new attack button press. It can be buffered, interrupted or redirected. The longest gap includes the opening and ending waits. A handoff counts a change in the soldier issuing consecutive commands. Simultaneous commands have no ordering. The partner column gives the first command by the second soldier, measured from tick zero.

| Encounter | Ticks | Commands | Longest gap | Handoffs | Partner |
| --- | ---: | ---: | ---: | ---: | ---: |
| Backstreets | 1100 | 9 / - / 9 | 157 / - / 135 | 0 / - / 0 | - / - / - |
| Badlands | 881 | 13 / 10 / 9 | 108 / 149 / 149 | 3 / 4 / 3 | 356 / 382 / 383 |
| Darkness | 750 | 11 / 9 / 9 | 102 / 189 / 123 | 2 / 3 / 3 | 240 / 369 / 252 |
| Fortress | 500 | 12 / 9 / 10 | 60 / 175 / 139 | 2 / 1 / 2 | 212 / 213 / 214 |
| Darkness rank 3 | 738 | 12 / 11 / 11 | 116 / 120 / 92 | 3 / 4 / 4 | 314 / 256 / 375 |
| Fortress rank 2 | 736 | 13 / 12 / 10 | 121 / 126 / 125 | 3 / 5 / 4 | 120 / 135 / 135 |
| Fortress rank 3 | 851 | 14 / 13 / 11 | 100 / 107 / 118 | 7 / 7 / 6 | 122 / 132 / 135 |
| Darkness idle | 1100 | 16 / - / 13 | 136 / - / 148 | 0 / - / 0 | - / - / - |
| Fortress idle | 1100 | 18 / - / 15 | 178 / - / 146 | 4 / - / 6 | 164 / - / 235 |

### Contact and damage

Range is the median separation in floor units at the command, before startup or recoil. It is distinct from the distance at actual contact. Hits and guards count contact events. HP is the player's remaining life at the end of that row's shared window.

| Encounter | Median range | Hits | Guards | HP left |
| --- | ---: | ---: | ---: | ---: |
| Backstreets | 1087 / - / 713 | 5 / - / 7 | 0 / - / 0 | 58 / - / 38 |
| Badlands | 1104 / 772 / 719 | 9 / 7 / 7 | 0 / 3 / 2 | 0 / 31 / 38 |
| Darkness | 1264 / 1157 / 1083 | 8 / 3 / 7 | 0 / 3 / 0 | 0 / 78 / 31 |
| Fortress | 1548 / 819 / 848 | 9 / 9 / 10 | 0 / 0 / 0 | 9 / 22 / 0 |
| Darkness rank 3 | 1363 / 770 / 987 | 8 / 8 / 9 | 1 / 1 / 1 | 14 / 10 / 0 |
| Fortress rank 2 | 1584 / 905 / 1514 | 7 / 10 / 9 | 0 / 1 / 0 | 23 / 12 / 0 |
| Fortress rank 3 | 1410 / 720 / 1148 | 10 / 10 / 7 | 1 / 2 / 3 | 17 / 0 / 25 |
| Darkness idle | 1297 / - / 1147 | 0 / - / 0 | 12 / - / 10 | 130 / - / 130 |
| Fortress idle | 1241 / - / 1156 | 1 / - / 3 | 13 / - / 11 | 118 / - / 85 |

### What changed in play

* **Darkness.** In the opening the partner starts 12 ticks late, down from 129 in the Classic 4 replay. The longest quiet stretch falls from 189 to 123 ticks against 102 in Expanded. The partner still takes four of the nine commands in Classic 5. Expanded's partner takes one of eleven. In the later rank 3 fight the lead now matches the mid and repeated right kicks at ticks 88, 135 and 183. Its next move is an uppercut at 276. Expanded uses a crouching poke at 231. The partner now arrives 61 ticks late, where it was 58 ticks early in Classic 4.
* **Fortress.** The opening lead uses 296, 295, 353, 353 and 295 at ticks 31, 78, 106, 152 and 198. Expanded starts at 30, 77, 105, 152 and 198. The partner now follows the mid with a kick at 214 and 256, against 212 and 254. Classic 4 waited for a jab at 389. After the kick the next Classic 5 command is still late at 396 versus 298. Against a stationary player the partner opens with the correct low kick but comes in 71 ticks late. The later rank 2 pair lands two extra hits and the rank 3 pair lands three too few.
* **Backstreets.** The first three mids are followed by a retreating kick. Both long kicks miss in this replay. At the first active frame of the first kick the physical separation is about 1,873 units, close to 1,858 in Expanded. The next jab comes 52 ticks early and the later mix still produces two extra hits.
* **Badlands.** The number of handoffs now matches. The opening still has 41 extra ticks in its longest pause. Both Classic versions land seven hits versus nine. Classic 5 leaves the player with seven more HP than Classic 4.

These are individual recordings. Different decision ticks, knockdowns or steering can change the next branch. A closer opening does not guarantee the same pressure throughout a stage.

## How the soldiers fight

* **Pressure and turns.** The partner draws its continuation chance independently, using the imported hit and defense thresholds. A soldier can move aside when blocking its partner. The partner can finish closing after the player blocks the lead. A low kick from the outside lane needs close range for a follow-up. The shared delay, decision ticks, string limit and wake protection still apply.
* **Movement and hits.** Soldiers keep their launch direction during a string. The later Darkness lead can carry a second right kick through recoil. The close long kick takes an initial step back based on the launch distance before the main retreat. In Backstreets a lone soldier at close range also takes a longer backstep to compensate for forward movement during a locked walk. The extra distance is set at launch and capped at one ordinary walking step per tick. Body collisions and the arena limits still constrain each step. A soldier whose visible pose gets stuck behind its partner can try a short diagonal sweep.
* **Hitboxes.** Native TTT2 capsules resolve intersections, height and defense. A horizontal check can reject a soldier contact only when both the physical position and recent visible pose fall outside the attack's reach. The jab, mid and retreating kick use limits of 1,384, 1,360 and 1,450 floor units measured radially, plus a 760-unit lateral limit and a check for targets behind the attacker. These are estimates from contact and miss samples. For example, the Expanded jab reached a guard at 1,367 and missed at 1,408. No check forces a hit or enlarges a capsule.
* **Recovery.** The importer reads each soldier animation's duration from the local or shared bank. The long kick uses 35 ticks through its last active frame and 25 for its return. An ordinary jab can link after 26 ticks, or 28 for the measured mid-to-jab variant. A jab that misses cannot continue like a blocked jab. A checked clip only gets one continuation decision. An interruption, a replacement actor or an expired window cancels it.

## Move coverage

Both soldiers have 18 verified native animations, up from 13. The importer validates the local move and hit records. The game checks the live actor's own table before starting the animation. Standing, rising, running and follow-up choices use different conditions. The Backstreets lead now mixes retreating kicks with single mids. The running kick requires at least six consecutive fast steps.

| Action | Expanded active frames | TTT2 active frames | Change |
| --- | ---: | ---: | --- |
| 301 | 16 | 16 | Replaced the standing right kick |
| 364 | 27–29 | 23–25 | Added sweep after a crouching poke |
| 373 | 11–12 | 14–15 | Added rising attack |
| 375 | 16 | 16 | Added rising left kick |
| 376 | 11–12 | 11–12 | Added rising right kick |
| 3805 | 15–16 | 15–16 | Added second kick after 376 only |

The remaining clips use the [Classic 4 mappings](CLASSIC-4.md). Running kick 305 is still active at 15–17 versus 7–8. The long kick is active at 29–30 versus 32–35. The source motion lengths and input timings do not replace native TTT2 animation, damage reactions or collision geometry. Move choices are weighted approximations. No reference recording or scripted sequence is played back during combat.

## Repeat the measurements

Regenerate the private headers with the [build instructions](CLASSIC-FORCE.md). Supply the matching local Expanded recording and the QA folder printed by each run. Include a Classic 4 QA folder before the Classic 5 folder to compare three runs. Add `--pressure` to see individual inputs and contacts.

```powershell
python Import-Force.py --check
.\Build.ps1 -TestsOnly
python -B -m unittest discover -s port/tools -p "test_force_*.py"
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Sustained -Chapter 2 -TimeoutSec 240
python QA/Compare.py --chapter 2 --sustained --ticks 1100 $expanded $classic4 $classic5
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Sustained -Chapter 3 -RankPair 3 -TimeoutSec 240
python QA/Compare.py --chapter 3 --sustained --pressure --ticks 1100 $expandedPair $classicPair
.\QA\Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Sustained -Chapter 3 -ObserveInput NEUTRAL -TimeoutSec 240
python QA/Compare.py --chapter 3 --sustained --ticks 1100 $expandedIdle $classicIdle
```

A sustained observation ends at defeat or after 1,200 observation ticks. A pass confirms collection of the encounter. It does not imply a clear or identical combat. Keep the recordings and all generated data private.
