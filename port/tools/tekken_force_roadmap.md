# Tekken Force development plan

## Classic 31 through 40 · 27 December 2026

This cumulative pass on `tekken-force-classic` follows Classic 30 at 5c0350a. It covers paired spacing, sustained attacks, banked launches, contact limits, soldier choices, four gates and the Doctor, controls and framing, leg armor, HUD and sound, and integrated replay checks. Each chapter has a local silent highlight from the same build. See [measurements](../../CLASSIC-40.md) and [verification](../../VERIFICATION.md).

The main remaining differences are Darkness timing after the launch, the last few ticks of the wall slide, how often the lead gets too close, and the bosses' late sequences. Repeat trials with different input and spawn timing before tuning around a single result. Preserve the separate offline profile and leave recordings and game files private.

## Classic 21 through 30 · 27 December 2026

The separate `tekken-force-classic` branch follows Classic 20 at 20a75a6. This cumulative build covers sustained pressure, flanking, strike contacts, guard and attack sequences, all gates and the Doctor, movement and lock, soldier silhouettes and gait, stage effects and camera, score and time feedback, and linked regression runs. Per-version videos are local captures of this build. See [measurements](../../CLASSIC-30.md) and [verification](../../VERIFICATION.md).

The first partner command moved closer to the Normal reference, and the rank-two Fortress pair sustained opposite sides. Later spacing, damage and crowding remain uneven. In particular compare both Darkness openings, the missing fourth palm, the Doctor's small attacks and the ordinary Fortress crossing. Check additional human inputs and roster campaigns before generalizing. Keep the private recordings, reference data, generated headers, profile and game binaries outside source control.

## Classic 14 through 20 · 27 December 2026

The separate `tekken-force-classic` build follows Classic 13 at 7afc670. The seven passes cover coordinated pressure, the four gates and Doctor, guard and launch displacement, native backward walking and visible rank stripes, lock and camera behavior, stage illustrations and sound cues, and roster and campaign validation. See [Classic 20](../../CLASSIC-20.md) and [verification](../../VERIFICATION.md).

The same executable cleared 17 stages across four linked Easy runs. Three keys were earned and the Doctor was defeated with 79 HP and 127,850 points. All nine native targets and 118 Python tests passed. The host matrix covers 1,008 combinations of fighter ID, outfit and difficulty. Live tests cover a sample of fighters and all four difficulty openings.

The average remaining HP difference at the five gates fell from 16.8 to 7.6 after 500 ticks. The soldier samples showed a wider HP gap despite closer attack ranges. If continuing fidelity work, prioritize the rank-two Fortress crossing, timing after launch recovery in Darkness and late Doctor probes. Compare repeated runs using identical inputs and a common window. Preserve the verified damage, wake-up, camera and earned-profile checks. Keep local game data and QA material private.

## Classic 8 through 13 · 27 December 2026

The standalone `tekken-force-classic` build follows Classic 7 at 9a22808. The completed passes cover enemy coordination, recovery and damage, all four gate bosses and the Doctor, locked movement and crouch, rank and key displays, and full campaign validation. See CLASSIC-13.md and VERIFICATION.md.

Four linked Jun runs on Easy earned all keys and defeated the Doctor on one executable. All 17 clears and two retries passed strict checks. The Doctor uses Fallen Garden because the previous arena obscured the fight. Preserve the distinct chapter index and check real frames during any change of arena. All nine compiled test targets and 115 Python tests passed.

Future fidelity work can focus on enemy intersections and pauses, boss sequences after the opening, knockdown follow-ups and differences between native hit volumes and the recorded contact regions. Keep side-by-side checks of spacing and outcome. Closer flanking alone did not reduce the mean HP difference in this sample. Retain the wake, points, profile continuity and same-build checks.

## Classic 7 · 26 December 2026

The separate build on `tekken-force-classic` follows Classic 6 at 9963970. It changes locked walking distance, pressure decisions, the approach to a standing guard, the timing of linked attacks and how later Fortress pairs move around the player. Validated soldier swings can catch a nearby partner without crediting the player. See CLASSIC-7.md for all nine Normal Xiaoyu comparisons and VERIFICATION.md for actual test coverage.

Use QA/Compare.py --spacing --pressure --ticks 1100 to measure median floor gaps, depth, opposite sides, time in close range, HP losses and attack timing. Compare the same input and slot occupancy across runs. All nine native test targets and 109 Python tests passed. Jun cleared Backstreets on Normal without retries, finishing with 86 HP, one heal and 20,700 points after the tally. Strict verification passed over 4,478 stage ticks with no framing misses. The linked campaign results below belong to Classic 6.

Next measure how the partner repositions after contact, particularly the three partner KOs in Expanded's neutral Fortress run. Check the later Darkness kick hit region, guard count and timing of subsequent handoffs before changing move selection again. Keep comparisons separate from the Play profile and preserve the wake and scoring checks.

## Classic 6 · 26 December 2026

Classic 6 follows 05c87b0 on `tekken-force-classic`. It covers the remaining Classic checks listed below. The original two-arena parent project is separate. See CLASSIC-6.md for the nine sustained comparisons, the Fortress pair, later Darkness, guarded approaches, falls, running kick and Doctor. VERIFICATION.md lists the actual builds, nine CTest targets, 104 Python tests, live throw, six selected clips, alternate fighters and difficulty checks.

Jun earned all three keys from zero in linked QA saves. She cleared all four stages and Underground on the final build with 133,500 points and 118 HP. Run one used Normal and the next three used Easy. The play profile stayed at zero. The verification notes distinguish the builds and earlier attempts.

The current limits are differences in late AI choices, attack spacing, standing guard, airborne follow-ups and native recovery. Exact frame parity across fighters is unproven. Keep generated headers, builds, game files, replays, logs, save profiles and private recovery archives out of Git.

## Classic 5 · 26 December 2026

Classic 5 follows fa8b9c6 on `tekken-force-classic`. It imports animation lengths, separates guarded and missed jabs, adjusts movement when soldiers get in each other's way and checks jab, mid and retreating kick reach against physical and visible positions. Both soldiers have 18 checked TTT2 clips. The nine sustained comparisons in CLASSIC-5.md cover the four openings, three later pairs and two neutral-input guards. See VERIFICATION.md for build coverage and results from nine CTest targets and 87 Python tests.

Next, investigate the gap after the Fortress partner's standing kick, the timing of later Darkness handoffs, excessive close contact and late guards. Measure the five new moves in live combat. Verify falls and camera framing, running kick startup, the Doctor, key progression and a complete campaign. Keep generated tables, game files, recordings, profiles and recovery archives private.

## Classic 4 · 26 December 2026

Classic 4 follows 3df7fb6 on `tekken-force-classic`. It separates a soldier's link timing from its return to neutral and lets the partner close during the shared wait. The importer checks 13 distinct attacks. The running kick has its own native move and the long kick steps back during startup. See CLASSIC-4.md for the four openings and three later pairs. VERIFICATION.md identifies each build, the nine CTest targets, 77 Python tests and limitations of the campaign replay.

Next, measure off-axis recovery and partner decisions in Darkness and the later Fortress pairs. Verify camera framing on falls, the running kick's startup, the Doctor's opener, full key progression and a complete final-build run. The earlier Jun attempt cleared three stages and lost to Heihachi. Strict camera checks failed. Preserve the separate play profile and keep all game data, captures, logs and local archives private.

## Classic 3 · 26 December 2026

This update follows 593ddd3 on `tekken-force-classic`. Both soldier slots can choose from the expanded native attack pool. The build adjusts pursuit, lane choice, turn handoff, locked walking, sidesteps, the sloping Fortress boundary and recoil. See CLASSIC-3.md for matched Normal recordings and VERIFICATION.md for the builds and scope. Eight CTest targets and 77 Python tests passed. The longest Jun campaign cleared three stages and lost to the Fortress boss. The Doctor and all four gate fights were measured separately.

Next, complete a final-build five-stage clear and check the full key progression. Measure low kick contacts, the running kick, the Doctor's opening, late gate pressure and throw and airborne reactions. Preserve the separate play profile and compare other fighters and difficulties. Keep private captures, game data, local archives and executables outside Git.

## Classic 2 · 26 December 2026

This update follows 8acaad7 on `tekken-force-classic`. See CLASSIC-2.md for direct Expanded comparisons of all stage openings, the Doctor and four isolated boss fights. The private importer paired 770 attack powers across 35 fighters on the measurement PC. The runtime tracks attack strings, slot holds, walk and sprint acceleration, standing jab recoil, the Doctor launch and KO slot timing. Seven CTest targets and 77 Python tests passed. Jun completed the three-key route on Normal at 129,580 points and 118 HP. The post-run power and boss adjustments used targeted replays. See VERIFICATION.md for exact scope.

Next, complete the full campaign on the final executable and earn all three keys from a fresh profile. Check the second soldier's command set, late strings, throws, landing time, alternate routes and other difficulties. Keep private data, builds and replays outside Git.

## Initial Classic Force branch · 26 December 2026

The independent `tekken-force-classic` branch starts from M14.18 at 0852db1. Its four stages and optional Underground fight use locally generated campaign tables. Read CLASSIC-FORCE.md, PORT-NOTES.md and VERIFICATION.md in the source root. Jun cleared Normal and earned one key. A separate earlier run with three initial keys completed Underground. The gameplay update imports the CPU, damage and camera rules using the local reference. See PARITY.md for the direct comparisons. The five-stage Jun replay passed with 135,590 points and 115 HP. Next, sample more fighters and difficulties, check native knockback and wake-up timing, validate timed damage on a live throw, and earn the keys in sequence on the updated build. Keep source control free of game data, profiles and captures.

## Parent branch history

The milestones and two-arena regression route below describe the original line of development.

**21 December 2026 · M12 parked at Grip14, M13 implemented, M14.18 Jun secondary attack segments identified.** Keep one attack owner. The milestone numbers in the new plan were free after M11. The local handover remains the record of earlier checkpoints. See [BUILDING.md](../../BUILDING.md) for launch, inputs, trace switches and both host test targets.

## Preserved milestones and dependencies

| Milestones | Work retained | Regression evidence |
|---|---|---|
| M0–M8 including 6A | Offline build, native practice hooks, independent actors, native paired combat and HUD foundations | Keep guest calls, real command history and stock modes isolated |
| M9 · PR #5 | Side camera publication, visible body correction, native duel movement, all-pair contact | A2–A5, B1–B5, C6. Keep the earlier fifth-model deformation report open |
| M10 · PR #6 | Four Tulip waves, GO, random solo boss, entrance and HUD fixes | C3, D1, D4 |
| M11 · PR #7 · 1cbbd3e | Stage 15, carryover, checkpoint and pursuit changes | D1–D4. Keep this two-arena route as the regression fixture |

Each arena has 2/3/4/4 Combots with three active slots, a replacement after removal in waves 3 and 4 and a reserved 300 HP boss. Each GO requires 4,500 mm. Every third Combot can drop a +30 HP item with a 550 mm collection radius. Preserve 16.16 health, the full-life cap, 100 points times wave per Combot and 1,000 per boss. Tulip (46) ends at 4,600. Release A and press again to enter 15 with the fighter, score and up to 30 extra HP. Run Clear pays 9,200 total. Loss takes precedence on a simultaneous KO. Back/View + A restores wave one, full life, the arena entry score and the same draw. Reselect starts a new run.

## M12 · Camera, movement, focus and regression · P0

Treat the supplied Bryan study (pages 2–9 and 12) as evidence of readable movement and exchanges. Timings below locate examples. They do not establish engine limits. Keep TTT2 moves, inputs, native reactions and damage. The upstream feasibility and alternate layout discussion on pages 10–11 is superseded by this fork.

| Work | Result and decision | Remaining acceptance |
|---|---|---|
| A1–A6 · 00:06–11, 00:47–49, 04:04–08 | 54 mm/tick outran normal 48. Four accepted sprint steps qualify for 62, with gate braking. Keep 48 walk and 120 sustained locked pursuit, 700/1,050 mm combat bands and fixed depth. Straight probe pan 1,159 → 341 mm, settle 41 → 14 ticks. Jun stop at equal 86 strides 1,082 → 297 mm, 39 → 12 ticks. | Repeat launch/landing, reversal at contact and both boss edges with native captures. Check resets and fades separately. |
| B1–B5 · 00:20–23, 01:57–59 | Preserve native locked travel. Latch depth through cycles, retain survivor poses and choose reachable support positions. Keep one strike owner. | Compare pose and root at both depth limits, contact escape and stall handoff. Resolve any visible clipping. Physical Miguel pass below. |
| C1–C6 · 00:11, 01:35–36, 03:38–42, 05:45–48 | Score initial acquisition and reacquisition only. Every eligible lock stays until an RB command or invalidation, superseding the earlier eight-tick challenger rule. Track spawn generations, freeze command basis during attacks, check both enemy inputs for owner, health, side, reach and depth. | Film crossover mid-string, paired depth dodge and late whiff. Legal second input observed at +7. Isolate interruption, KO and reset at the deadline. Verify separated and clustered hit pairs before changing side-view fallback. |
| D1–D4 | Jun completed eight gates, two bosses and a 9,200 point run. Stage 15 retry returned 4,600 and full HP. Stock Arcade and Practice screens checked. | Force pause and reset observed. Repeat held A, reselection, simultaneous loss, stock damage and manual controller paths. |

**Earlier M12 comparison.** Three audited Jun clears covered 69,297 ticks with no stale selected generation or redirection of a committed identity. The last combat build transferred 44 → 74 HP and finished with 85 HP. It logged 321 of 35,624 fresh pair samples with estimated sphere overlap over 100 mm, up to eight ticks continuously. Direct reach retains the normal telegraph. An opponent beyond 700 mm now needs four consistent body-contact samples before windup. Early depth escape and retreat cancelled starts. Late movement can still be hit. The final camera-only fix retained GO deceleration through rounding noise, changing a recurring 746 mm / 32 tick stop to 297 mm / 12 ticks in both repeats. Both host targets passed.

**M12 playtest follow-up · 16 December.** Miguel’s 60-tick left approach at pullback 50 had six reverse steps above 1 mm, peaking at 56.57 mm. Removing duplicate animation translation from the body spheres left zero in the repeat. The same correction covers blocked lunges. The gold chevron follows the displayed stance and resets on a new generation. Its 95th-percentile movement relative to projected stance fell from 119.81 to 0.69 pixels at 1280 × 720, excluding reset boundaries. Jun’s native run animation was active on 93/94 double-tap sprint ticks and 100/101 RB + Right sprint ticks. Both crossed into wave two.

The revised Jun route covered 22,514 ticks, eight gates, two boss draws, 165 → 180 HP at transfer, 141 HP at Run Clear and a successful retry at 4,600 points. Across 4,304 stable movement samples, the animation and pose routines both received the selected actor. Native reactions retain their attacker. No stale selection, live automatic switch or committed identity redirection was observed. Both host tests passed.

**17 December · Late model and head update.** A 13,490-pose C++ replay reduced the worst estimated residual from 96.22 to 0.99 mm. The two reference contacts at 19,342–19,343 went to zero. A later native model update could still replace the swept translation. The model pass now reuses the approved horizontal position while publishing eligible attacks and defenders. Native head tracking uses the living selected generation during its own late calculation. The first two-sided repeat reduced the median absolute head angle on 20 common Miguel frames from 121.82° to 18.13°. A further fix covers the enemy's own committed lunge during a player reaction.

**18 December · launch attacks and wave transitions.** The model pass now keeps the arena’s swept X/Z through identified launch reactions, their continuous recovery and the transition back to idle. A final locked walk sample checks the recovering opponent’s displayed position. GO sprint distance is consumed once and the existing no-target look guard remains in place. Compare the last joint 0 sample at each wave gate with the preceding tick. The local replay report lists the builds, coverage and remaining cases.

**18 December · attack into walking.** The late walk publication now reuses the swept return pose during a standing transition. Standing lunges use the same depth band as the gameplay root. The local shortLaunchWalk02 replay and walkThrow02 cover three waves and eight X+A attempts. The native throw exit remains separate from standing recovery.

**18 December · backward slide and Miguel's X+A.** Standing lunges share the walk collision limits and small forward leads stay in place during pursuit. The skin update reuses the accepted X/Z after hit resolution. Miguel's paired spin uses one display origin until release. Local shortLaunchWalk05 reached wave four and reduced the largest measured backward component in approach windows to 1.22 mm. Seven of eight walkThrow10 attempts completed for 35 HP. See the local report for the unaligned reference, captures and scope.

**18 December · throw recovery and crowd contact.** Miguel's X+A consumes successive animation deltas after the spin so a moving blocker cannot release a stored displacement. Low attacks, falls, get-ups, nearby guards and a finishing attack at GO retain their swept positions. Local shortLaunchRelease05 reached wave four with one estimated overlap above 1.05 mm in 12,024 matched player encounters. See walkThrow15 for the throw comparison.

**18 December · attack exit and contact.** The first pursuit step now rejects movement left over from the old facing. A short dash lead survives target loss after a KO. Standing recoveries retain their swept positions, including pinned counterhits and grounded follow-ups. In shortLaunchPrecision05, 17 attack exits and 131 early approach samples had no reverse step over 1 mm. Estimated overlap peaked at 1.00 mm in 10,999 pairs. The interrupted get-up in walkThrow17 no longer jumps to a blocked root. In walkThrow18 all three interrupted attempts entered walking with a 0 mm step. Check neutral settling and the unanchored torso at tick 678 in the local report.

**19 December · Miguel’s grab and stopping.** Grip06 measures all three fighters at the hip and chest during X+A and moves the bystander clear of the held fighter. In walkThrow26 and walkThrow27, peak residual overlap measured 0.01 mm in 562 grip frames. The displayed position stayed still across 32 releases. One D-pad stop brought the gameplay position 12.95 mm back to the displayed position. Jun stopped cleanly on all 34 releases in shortLaunchGrip06 and reached wave four with nine KOs.

**19 December · Grip10.** In walkThrow35 and walkThrow36, the largest reverse step in 1,199 sustained walking samples was 0.0006 mm. The last frame before neutral showed no backward movement. All 32 stops stayed still. In 477 grip frames, the legs cleared each other and the held fighter cleared the bystander. Both arms cleared on release, and the waiting guard cleared the swing and follow-through.

Jun reached wave four in shortLaunchGrip10. The saved tests cover the late change of position when target lock returns, and a packed guard with enough room to slide around a neighbor.

**19 December · Grip13.** Miguel’s X+A now uses a two-link arm adjustment in the skin pass. The paired pose keeps both floor positions and the wrist orientation. In walkThrow40 and walkThrow41, 96 opening, 525 hold and 49 release samples showed no arm crossing. The palm stayed in contact on all 283 adjusted samples. Seven throws dealt 35 HP each and nine were interrupted. The forearm still presses about 14 mm into the soft torso or head volume at closest contact. Both input routes also passed the idle lean and post-grab walk checks.

**19 December · Grip14.** Check both forearms against the chest and head. The palm now follows the chest on frames 4–6, with a small wrist turn during the hold. In walkThrow42 and walkThrow43 all 548 paired samples through frame 59 kept palm contact. Three interruption samples showed an estimated 0.30 mm at the head as the damage check discarded the old pose. No other forearm crossings against the chest, neck or head appeared in 560 paired samples through frame 61. Six completed throws dealt 35 HP each.

**Next engineering check.** Verify the X+A wrist connection in both directions at each depth limit with a physical controller. Check the first two frames for a sudden change in elbow angle and the later hold for contact at the cheek. Repeat the grounded follow-up during live play and review the target marker during Miguel's spin. Test the release into depth movement. Check other launch reactions with different fighters, paired attacks, native guard and spinning moves. Distinguish screen occlusion from model overlap. Keep comparing final joint positions with the aligned body spheres. Check fifth-model deformation, owner turns reaching 300 ticks after evasion and interruptions on the follow-up tick. Repeat Miguel on a physical stick and D-pad at both depth limits. The local transfer's TTT2-M12/PC-RESULTS.md records trial names, hashes and outstanding cases. M12 is parked at Grip14. Keep its outstanding controller checks open.

**M12 exit.** Rebuild the desktop game and run both host suites with assertions enabled. Compare the same fighter, input timing, camera setting, arena and wave. Split camera deltas at loads and resets. For the GO stop use right 85 ms, neutral 85 ms, right 1,420 ms. Also hold 2,050 ms to cross. Measure accepted stride, camera gap, pan over 90 stationary ticks, and first tick with speed below 0.1 and gap at most 702 mm. The host probe targets at most 600 mm further pan and 30 ticks. Repeat with the stationary override and pullbacks 0/50/200. Record any exceptions for A1–D4 before closeout. Keep traces and guest assets outside Git.

**Physical Miguel check.** Record pad model and mapping. Run Tulip at 50, D-pad first, then left stick. Facing each way, walk into a fighter and hold forward, back-walk and guard, then double-tap each depth direction and hold the second press through an RB cycle. Hold RB at least 300 ms, release, dash freely and tap RB mid-dash. Repeat after a KO. Check the first 30 pursuit ticks for a reverse step, input loss, wrong move, camera kick, overlap or snap. Scripted D-pad and stick playback reproduced two stance resets of 84.4 and 19.8 mm. Carrying the short displayed lean into the first swept native stride removed both reversals in the repeat. Hardware remains pending.

## M13 · Game flow, difficulty and pause menu · P1

### M13.1 · Selection and loading

After one fighter confirmation, register two Combots and the boss directly. Practice supplies the third Combot. Skip automated enemy picks and their sounds. Keep the player confirmation and normal game audio. Show an animated stage and entry-score panel until gameplay. Check both stages, cancellation, timeout recovery, the first wave, the boss draw and retained fighter. Keep stock modes unchanged.

### M13.2 · Enemy difficulty · implemented

After fighter confirmation, use the D-pad or left stick to choose Easy, Normal, Hard or Very Hard. Release the direction and press A to confirm. Normal preserves Grip14 timing. The other levels adjust approach, opening delay, handoff pause, windup and recovery. All keep native hit detection, damage and one attack owner. Miguel on Tulip opened and retried on all four levels. Host tests cover stage transfer. Check boss recovery on a physical controller and repeat a full campaign.

### M13.3 · Force pause menu · implemented

Start opens five Force actions. Use up or down and A to select. Retry Run starts Tulip at full life and zero score. Retry Stage restores wave one of the current arena at full life with its entry score and roster. Character Select returns to fighter selection. Change Difficulty starts at the current level and resumes in place on confirmation. B cancels the picker. Exit returns to the main menu. Start or B resumes from the pause list.

**Verification.** Miguel changed from Normal to Hard without resetting the encounter. Both first-stage retries kept Hard. B and Start resumed. Character Select and Exit returned to their native destinations. Jun on Easy tested both stage-two retries at 4,600 and zero points respectively. See handover/START-HERE.md for replay checks. Repeat rapid inputs on a physical controller and check stock Practice and Arcade.

## M14 · Encounters and pressure · P1, in progress

**First encounter.** Tulip wave one starts with the left Combot. The right Combot enters 72 simulation ticks later. The stage plan keeps this timer separate from KO replacements and gates. The Normal idle replay recorded four lead-to-support handoffs at 24 ticks after recovery. Retry restarts the timer. The opening pays 200 points. Keep single attack ownership while measuring pressure. See handover/START-HERE.md for tests and limitations.

**M14.2.** Both arenas add a rear arrival at +90 ticks in wave two, opposing flanks in wave three and a rear pair in wave four. Waves three and four each replace the first removed slot from the opposite side after 42 ticks. Keep one attack owner. See handover/M14.2-Encounters.zip for the test route and limitations.

**M14.3.** Hard and Very Hard Tulip tests recorded eight confirmed floor recoveries. No strike command or damage preceded restored movement after floor contact. One Very Hard windup began early. The shortest observed interval from walking availability to a strike was 14 ticks. The extra red Combot now requests a fall once and retires a stalled KO pose promptly. See handover/M14.3-Pressure.zip for the replay scope and remaining checks.

**M14.4.** A Hard replay cleared both arenas after one retry. In separate trials one post-entry enemy remained outside the frame for 1,736 ticks in a Normal boss fight and 1,582 ticks in Very Hard wave four. No offscreen attacker was confirmed. The Hard audit flagged a Miguel strike eight ticks before walking returned, an ambiguous recovery during attacks and three unexplained 40 HP drops in boss fights. See handover/M14.4-Late-Pressure.zip before changing attack timing. Keep concurrent attacks disabled.

**M14.5.** Recovery protection now lasts through get-up until movement or a buffered standing attack is available. The three 40 HP events were native Co_runspA00 branches outside the scheduler. The boss filter resolves names across move tables. The patched Very Hard Miguel trial recorded the next command 15 ticks after movement returned. See handover/M14.5-Wake.zip for test details and pending checks. Keep concurrent attacks disabled.

**M14.6.** The Hard transfer from Tulip to arena 15 carried 4,600 points and restored 55 to 85 HP. The second-arena checker separates retries, verifies the M14.5 guard fields and requires a winning late-wave recovery with --wake. See handover/M14.6-Arena-Two.zip for replay results and limitations. Keep single attack ownership.

**M14.7.** Kazuya and JACK-6 played both arenas on Very Hard with four different boss draws. Use check_force_very_hard.py with two --run LOG TRACE pairs. See handover/M14.7-Very-Hard.zip for the results and outstanding contact tests. Keep single attack ownership.

**M14.8.** Very Hard Jun replays cover both sides of a boss knockdown, wake-up kicks, reversals, throws, a clean miss, two depth cancellations and simultaneous damage to two live opponents. Repeat posture 13 recovery and inspect the 2,051.8 mm side-view contact before tuning. Use check_force_interactions.py with matched launch logs and traces. See handover/M14.8-Interactions.zip. Keep one attack owner.

**M14.9.** The long Feng wait followed missing posture 13 input. Right started get-up after six ticks and A produced a 13 HP kick. Native A+B contacts reached 2.04 m and 2.24 m. Inspect the separate 2.95 m side-view contact before tuning alignment. Use check_force_recovery_reach.py and handover/M14.9-Recovery-Reach.zip. Preserve M14.5 and the single attack owner.

**M14.10.** The 2.95 m hit needed both alignment adjustments. Four of 24 damaging secondary fallback contacts in three Jun samples had gaps even ignoring depth. Shorter contacts can miss while longer ones overlap. Test a projected-overlap check on secondary fallback hits in isolation before tuning. Preserve native hits and single attack ownership. See handover/M14.10-Alignment.zip.

**M14.11.** The optional projected-overlap check preserves native contacts and tests secondary fallback hits only. Initial KO bypasses led to bounded tracking of the lost target during the same move. Four final isolated trials cleared wave three with multi-target damage. Keep TTT2_TF_SECONDARY_OVERLAP unset by default and retain single attack ownership. See handover/M14.11-Overlap.zip for results and remaining comparisons.

**M14.12.** Strict and 10 mm both cleared the Very Hard Jun route with one arena 15 retry, eight completed throws each and deliberate target changes in both arenas. Five of 2,049 queries fell between the thresholds. One 10 mm fallback dealt 6 HP at a 5.326 mm gap. Keep the experiment off by default and retain single attack ownership. See handover/M14.12-Campaigns.zip for evidence, limitations and the next comparison.

**M14.13.** Very Hard strict overlap cleared both arenas at 9,200 with Kazuya against Leo and Wang Jinrei and Feng against Craig Marduk and Bryan Fury. Across all attempts the checker counted 68 multi-target ticks, 43 native and 120 side secondary damage events. Strict skipped 1,134 of 1,357 queries. No solo boss checks or unchecked same-move follow-through were found. Three next-tick Feng contacts had fresh overlap and one was native. Review the 2.595 and 5.602 mm skips before tuning. See handover/START-HERE.md and check_force_strict_styles.py for inputs and limits. Keep strict opt-in and concurrent attacks disabled.

**M14.14.** The two arena 15 wave-four cases had positive projected gaps of 2.595 and 5.602 mm and native clearances of 698.381 and 5.747 mm. Both defenders kept their HP through eight subsequent ticks. Strict is now the default for secondary retries after a native miss. Use TTT2_TF_SECONDARY_OVERLAP=off for the previous behavior or 10mm to compare. Keep one attack owner. See check_force_borderline.py and handover/START-HERE.md. The isolated M14.14 build ran Roger Jr. on Very Hard with the overlap setting unset. Tulip waves 1-3 cleared at 2,000 points and 157 HP. All 102 secondary queries used zero allowance. Strict skipped 92 and allowed 10. Five ticks damaged multiple enemies. The encounter checks flagged no pressure or follow-through issues. This live run stopped after wave three.

**M14.15.** Jun cleared both arenas on Very Hard at 9,200 points and 45 HP with strict overlap enabled by default. Both boss fights recorded steps in both depth directions and zero secondary checks. Across all Jun attempts, strict skipped 1,242 of 1,343 queries and preserved 31 multi-target damage ticks. No attack ownership or pressure violations were flagged. See check_force_strict_route.py and handover/START-HERE.md. Review the 3.018 m and 2.661 m secondary contacts at Jun ticks 32742 and 10466 with synchronized frames before changing reach. Keep one attack owner.

**M14.16.** The 3.018 m hit at tick 32742 passed strict by 0.194 mm. Nine matched ankle sweeps estimate 93-100 mm of side-plane separation. The original lacks tick-labeled joint captures, so exact pixel contact remains unresolved. A separate 2.803 m hit at tick 7023 gave 28 damage despite 470 mm native clearance. No gameplay tuning. See check_force_jun_reach.py and handover/START-HERE.md. Capture tick-synchronized camera and joint evidence before tuning. Keep one attack owner.

**M14.17.** Five Very Hard trials recorded 3,806 frames and 23 verified 28-HP secondary contacts. Ten showed estimated shin and foot clearance in all three sampled views. Arena 15 wave 4 hits at 3,000.5 and 3,164.8 mm showed projected overlap in all three views, both on frame 28. The original frame 30 hit was not reproduced. A separate Tulip boss framing warning needs review at tick 11161. See check_force_reach_frames.py and handover/START-HERE.md. Keep strict overlap and a single attack owner. No gameplay tuning.

**M14.18.** Offline analysis of the five M14.17 trials attributed all ten separated frame 26 hits to the second segment from right hip to ankle. The ankle sweep stayed 243.86 to 244.62 mm above every hurt volume. Eleven other hits with projected overlap also depended on the second segment. A bent-leg comparison still admitted all ten through the thigh. Review trial 1 tick 4899 against overlapping controls before tuning. See check_force_reach_frames.py --segments and handover/START-HERE.md. Keep strict overlap and a single attack owner.

At 00:11–13, 01:57–59 and 03:38–42 two opponents can contribute to one exchange. The number of visible bars does not set this project's roster limit. Maintain the timed entries and KO replacements in Stage and UpdateStage. Distinguish entry, approach, support, strike and disengagement. Retain three active slots, ordered bars, solo boss and rewards. Measure support approach, recovery handoff, offscreen damage and wake-up windows before considering concurrent starts. Only then vary reach, recovery and telegraph by profile or boss.

**Exit.** Repeat 13 Combot removals and a boss per arena without starvation, recurring unseen damage, permanent wake-up pressure or duplicate payouts. Show one clean miss, a depth dodge and an eligible multi-victim exchange.

## M15 · Route and boss approach · P1, planned after M14

At 00:06–11, 00:47–49, 01:06–12 and 05:58–06:00 travel and fights alternate without visible rollback of cleared sections. Keep local position, 4,500 mm gate fraction, maximum progress and fired waves separate. Stage::Tick owns transitions. Publish cumulative progress alongside StageHud::From's local bar. Give the boss a bounded region with a safety release, stable axes and no early targeting of the reserve.

**Exit.** Verify all eight crossings in one run. Retreat, airborne reaction, RB cycle and slot reuse cannot repeat or skip a fight. Stage display and checkpoint agree. Retry rebuilds only the current stage from wave one.

## M16 · Pickups, time and score · P2, planned after M15

At 04:04–10 two items occupy different depths. An item is visible around 01:08 at the boss. Replace the single item state with stable IDs, positions and explicit expiry. Snapshot before actor reuse, publish a list via the immutable HUD, preserve the amount, radius and cap, and test persistence into another wave and the boss. Define retry and transfer clearing explicitly.

Timing stays optional pending owner approval. The recording shows 60 seconds initially, +2/+4/+6/+8 awards and a displayed maximum of 99. The first three boss time and bonus sums are 40/50/60. Test a configurable allowance less elapsed boss time floored at zero as a hypothesis. Pause during menus and loads, keep time running through camera holds and define timeout, KO and checkpoint precedence. No verified hidden cap, enemy reward table or clear formula. Keep default runs untimed.

**Exit.** Two pickups remain independently collectible, capped healing cannot be banked and every removal pays once across slot reuse. Untimed score remains 9,200. Any timed variant needs overflow, slow boss, expiry, pause and simultaneous KO tests.

## M17 · Route variety and presentation · P2, planned after M16

Bryan's street, rocky ground, bridge and uphill fortress provide variation examples. Generalise Stage::CanContinue, Run::Advance, selection, results and HUD together. Check walls, depth range, entry visibility and camera clearance per existing TTT2 arena. On slopes sample ground per actor, smoothing ground elevation for the camera independently of launches. Keep scope and arena additions subject to owner approval. No assumed boss order or asset imports.

**Exit.** Every enabled route continues, retries, clears and returns to selection without clipping, floating pickups, hidden fighters or checkpoint leakage. Retain both current arenas for regression.

## M18 · Release evidence · P3, planned after feature acceptance

Repeat Jun's full route, Kazuya's crowd and physical Miguel on both controls. Include keyboard, scripted and manual play, pullback extremes, widescreen HUD, stock Arcade and Practice, pause, reset, all checkpoint outcomes, reselection and boss draws. Compare frame continuity and performance with diagnostics off. Check the extra actor's mesh separately from floor spacing.

**Exit.** Publish reproducible launch, controls, settings, checkpoint, trace and exception notes. Exclude guest files, recordings and diagnostic logs from release artifacts.

## Differences from the proposal

The proposed M12–M18 labels fit the first available numbers. M12 retains one strike owner, fixed depth, native damage and the existing route. Support routing and input validation belong to the fundamentals pass. Encounter authoring, boss-specific bounds, persistent items, timers and extra arenas remain future work. Controlled host fixtures and segmented native replays supplied the comparisons. The bounded depth variant was evaluated by reprojection only. The old upstream feasibility phase is unnecessary.
