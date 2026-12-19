# Tekken Force M13.2 · Enemy difficulty

## Resume

Start on tekken-force-m13-difficulty, based on M13.1 at 96d1508. Check Git status and read BUILDING.md and port/tools/tekken_force_roadmap.md. Preserve the tested Grip14 and M13.1 builds and their profiles. Build M13.2 separately. Keep private logs, game data, captures, builds, saves and local history outside the public repository. Include an updated documentation ZIP and verify the private per-commit recovery bundle with every commit. Do not push or merge without authorization.

## How to play

Confirm a fighter, release the controls and choose Easy, Normal, Hard or Very Hard with the D-pad or left stick. Press A to confirm. Each new character selection starts at Normal. The difficulty belongs to the run and survives retries and arena transfer.

## Enemy timing

The table shows opening wave settings. Approach is the attacker's movement limit in millimetres per tick. Other columns are simulation ticks. Successive waves subtract 3 from the handoff pause, 1 from windup and 5 from recovery, through the solo boss. Damage, reach, native hit logic, support movement and the one-attacker rule stay unchanged.

| Difficulty | Approach | Opening delay | Handoff pause | Windup | Recovery |
| --- | ---: | ---: | ---: | ---: | ---: |
| Easy | 11 | 72 | 36 | 24 | 72 |
| Normal | 14 | 45 | 24 | 18 | 54 |
| Hard | 16 | 36 | 20 | 16 | 48 |
| Very Hard | 18 | 27 | 16 | 14 | 42 |

## Checks

Both host suites passed. Coverage includes the original Normal values across all five waves, difficulty ordering, menu input release, artwork refresh and retention across retry and transfer.

All four Miguel openings on Tulip retained difficulty on retry. A held confirmation did not skip the menu. The first windups began at ticks 233, 201, 189 and 178 relative to the first trace sample, from Easy through Very Hard. The first issued strikes were at ticks 257, 219, 226 and 208. Hard and Very Hard cancelled their first windups and approached again. Keep the existing strike eligibility checks. Difficulty changes timing and does not guarantee the order of successful hits. These are individual observations, not averages.

With TTT2_TF_DIAG=1 and TTT2_TF_SELDIAG=1, run python port/tools/check_force_loading.py LOG --difficulty very-hard. The other names are easy, normal and hard. Add --transfer to check both arenas in one run.

## Remaining work

Review balance on a physical controller, especially boss recovery and wake-up windows. Repeat the full two-arena campaign after difficulty changes. Keep earlier manual audio and Grip14 checks open. Next is M13.3, the five-action Force pause menu. Use the run's current difficulty when opening Change Difficulty. Keep stock modes intact and preserve the original entry score on Retry Stage.
