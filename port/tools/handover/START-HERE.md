# Tekken Force M14.13 · Strict overlap across fighters

## Resume

Use tekken-force-m1413-styles based on M14.12 at 5375898. Check branch and Git status first. Read BUILDING.md and port/tools/tekken_force_roadmap.md. M14.5 remains the playable build. M14.13 adds replay checks and documentation only. Leave TTT2_TF_SECONDARY_OVERLAP unset by default. Keep concurrent attacks disabled. Preserve all builds and profiles. Include a fresh documentation ZIP and verify the private recovery archive for every commit. Keep captures, logs, builds, saves and assets private. Do not push or merge without authorization.

## Evidence

Two Very Hard campaigns ran from character selection on separate profiles with byte-identical copies of the M14.11 diagnostic executable. Both used strict overlap and automatic boss draws. Counts include defeats. Compare these with the Jun runs in M14.12 as coverage of other fights. Different inputs, fighters and opponents prevent direct balance comparisons.

| Fighter | Arena | Boss | Attempts | Clear HP | Skips / queries | Multi-target ticks | Native secondary | Side secondary | Distinct moves |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| Kazuya Mishima | Tulip | Leo | 2 | 27 | 429 / 512 | 24 | 8 | 50 | 16 |
| Kazuya Mishima | 15 | Wang Jinrei | 2 | 104 | 269 / 315 | 18 | 14 | 30 | 8 |
| Feng Wei | Tulip | Craig Marduk | 1 | 52 | 130 / 180 | 15 | 11 | 21 | 17 |
| Feng Wei | 15 | Bryan Fury | 2 | 98 | 306 / 350 | 11 | 10 | 19 | 13 |

Both cleared at 9,200. Kazuya lost to Leo and then in arena 15 wave four. Feng lost in arena 15 wave three. Transfer HP was 57 and 82 respectively. Retries restored 180 HP and the stage score. No pressure violations were flagged. Kazuya hit three enemies on one tick in the Tulip retry. No secondary queries ran against solo bosses.

Kazuya's alternating and A+B windows recorded 302 and 24 damage ticks. Feng's X,X,Y and mixed windows recorded 27 and 24. All four styles showed secondary checks in both arenas. The check remained active on 14 post-KO queries and skipped 13. No unchecked follow-through was found within eight same-move ticks.

Four Feng contacts damaged a previously skipped opponent one tick later. New projected gaps at ticks 3575, 7047 and 22386 were -39.406, -108.863 and -243.705 mm. Tick 23479 landed natively after a 16.797 mm skip. Only two queries across both campaigns fell in the positive 10 mm band. Strict skipped 2.595 mm at Kazuya tick 30474 and 5.602 mm at Feng tick 22701. A 10 mm allowance would permit testing both. Damage remains unknown. Review those two frames visually before changing the default.

All 51 unit tests and both M14.12 Jun replays passed. The checker now restarts attempt numbering on arena transfer.

## Repeat

Use the private M14.11 diagnostic build with M149_CONTACT=1, TTT2_TF_DIAG=1, TTT2_TF_SELDIAG=1, TTT2_TF_SECONDARY_OVERLAP=strict and a fresh TTT2_TF_GAMEPLAY_TRACE path per campaign. Leave boss and wave overrides unset. Select Very Hard and progress through both arenas. Retry Stage on defeat.

* Kazuya uses X,Y repeated three times at close range and a short approach into A+B,X early in waves 2–4.
* Feng uses X,X,Y early in waves 1 and 3 and directional B,A,Y in waves 2 and 4. Fall back to alternating X,Y.
* Both approach with directional Y then directional X from midrange and against bosses. Tap RB in crowds. Hold and retap in wave three.

Keep the controller transcript beside its trace. Each command line uses elapsed seconds, observed tick, wave, phase, reserved zero, HP and a tuple of button, hold and gap strings. For example `0.32 1853 1 0 0 180 ('X 100 140', 'X 100 145', 'Y 120 210')`.

```
python -B -m unittest discover -s port/tools -p "test_force_*.py"
python -B port/tools/check_force_strict_styles.py --kazuya LOG1 TRACE1 PAD1 --feng LOG2 TRACE2 PAD2
```

The checker counts contact-backed HP drops on surviving enemies. A multi-target tick needs the same player source hitting at least two enemies. Move values are distinct trace identifiers at damage ticks. The input window starts one tick after a command and ends at the next command, wave boundary or 80 ticks, whichever comes first. Buffered actions can cross that boundary. These windows show exposure and cannot identify a particular animation. Skipped queries count rejected fallback tests, not prevented hits. The solo bosses test that the filter stays out of one-on-one combat.
