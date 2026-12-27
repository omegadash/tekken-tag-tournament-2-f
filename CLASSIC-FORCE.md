# Classic Force for Tekken Tag Tournament 2

## Build a private copy

This branch starts at M14.18. Use your own game files and the Windows Force toolchain. Python 3.9 or later reads the US disc and Expanded 1.6.0 files locally. The importer checks the input hashes and generates three ignored headers. Run it before compiling.

```powershell
python Import-Force.py "C:\Games\tekken3-expanded-1.6.0"
.\Build.ps1 -Base "C:\Codex\M12-New-PC"
.\Play-Classic-Force.cmd
```

The base folder supplies BuildTools, Dependencies and Game. The build reuses M1417-Build\tekken_ppc.lib when available. Pass `-RecompilePpc` to compile that library locally. The build seeds Play with runtime libraries and initial settings, preserving existing progress on rebuilds. The original M14 development instructions describe the parent branch. Use the commands here for Classic Force.

## Start the game

Double-click **[Play-Classic-Force.cmd](Play-Classic-Force.cmd)**. At the title screen press Start, confirm the local profile and select **TEKKEN FORCE** at the top of the main menu. Choose one fighter, then a difficulty. Normal is the default. The game loads the opponents and stage automatically.

This is a separate offline Windows build. It uses the local TTT2 game files in `C:\Codex\M12-New-PC\Game`. If that folder is moved, set `TTT2_GAME_DIR` to the new Game directory. Use the launcher so the executable gets the correct offline mode, settings and private profile.

[Classic 31 through 40](CLASSIC-40.md) revises paired approaches, retreating kicks, wall reactions and the gate duels. Watch for the new leg armor on each rank, an earlier camera adjustment for approaching enemies and the ten-second countdown strip. When the HUD offers **RB LOCK ON**, tap RB to reacquire a target. Movement now carries the first walking steps across the GO boundary too.

[Classic 21 through 30](CLASSIC-30.md) adds new attack choices and flanking behavior, revised contact and gate timing, rank-specific sleeve shapes, sideways walking, three-fighter camera adjustments, stage effects, KO time feedback and a staged result tally. The local build uses the original TTT2 rig and arenas. The move-by-move comparisons explain the remaining differences.

A sprint can continue for up to nine ticks into a clear encounter while Right is held. Let go of Right to stop it immediately. Once combat begins, RB controls targeting. Releasing the sprint modifier at the boundary will not cycle targets. See [Verification](VERIFICATION.md) for private gameplay recording.

[Classic 14 through 20](CLASSIC-20.md) covers coordinated attacks, boss sequences, hit reactions, targeting, camera and stage presentation. The new stripes below a soldier match the rank stripes above its life gauge. The gold arrow still identifies the current target. The moving GO arrows and a short sound mark an open path. [Classic 8 through 13](CLASSIC-13.md) covers the preceding changes. Rebuild the local tables before updating from Classic 7 or earlier.

[Classic 7](CLASSIC-7.md) compares soldier pressure, positioning, handoffs and standing guard with Expanded. [Classic 6](CLASSIC-6.md) covers knockdowns, missed follow-ups, camera framing, the Doctor and the [linked campaign checks](VERIFICATION.md). [Classic 5](CLASSIC-5.md) compares sustained attacks, handoffs, contact distances and recovery in nine encounters. [Classic 4](CLASSIC-4.md) compares pressure from both soldiers, their attack choices and recovery with Expanded. [Classic 3](CLASSIC-3.md) covers soldier attacks, combat movement, knockback and comparisons with Expanded across the four stages, the gate bosses and Underground. See also [Classic 2](CLASSIC-2.md) and [the first comparison](PARITY.md).

For the broader power mapping, the importer also reads the supported TU3 Game directory. Set `--tag-game` to that directory if it differs from the default base. Without `data006.bin`, it falls back to the two verified Xiaoyu jabs and, if installed, Jun's standing jab. The same file supplies both soldiers' individual attack animations. Without it, Classic uses native commands for the lead soldier and a verified jab for the second. Missing guest combat packs omit the corresponding guest mappings. Rerun the importer and build after installing packs.

## Playing

| Action | Controller | Default keyboard |
| --- | --- | --- |
| Move, navigate | D-pad or left stick | Arrows |
| Punches | X, Y | Z, X |
| Kicks | A, B | A, S |
| Run during GO | Hold RB + Right or double-tap and hold Right | W + Right or double-tap and hold Right |
| Step around a target | Tap and release Up or Down. Double-tap and hold to keep moving. | Same with arrows |
| Cycle targets | Tap RB | Tap W |
| Free movement, then target nearest | Hold RB for 0.3 seconds, release and tap to lock again | Hold W, release and tap W |
| Confirm or continue after the tally | A | A |
| Retry current stage | Back/View + A | Backspace + A |
| Pause, restart run, change fighter or exit | Start | Enter |

Press toward the right during scrolling fights. You can pass groups while other enemies enter. When **Defeat the enemies** appears, the camera holds until the required enemies fall. When locked on, release Up or Down within nine simulation ticks to step. Holding Down beyond that window starts a crouch. Holding Up allows a jump. Directional attacks take priority. Watch for the gold target arrow.

* Start with 60 seconds and 130 HP. The rank tabs above the enemy life bars show the time gained per KO. Crow gives 2 seconds, Falcon 4, Hawk 6 and Owl 8. The clock caps at 99 seconds. A knockout or an expired timer ends the attempt.
* Walk over chicken to recover up to 50 HP. The pickup disappears even at full life.
* Each stage restores full life. Points and remaining time carry over. The first three bosses award extra time for fast clears. Wait about two seconds for the tally, then release and press A.
* The key ring shows how many keys you have. Clear the four regular stages three times to earn the three keys. Start another run and clear the Fortress to open Underground. Defeat the Doctor to record completion. After that the normal route ends at the Fortress. This progression affects Classic Force alone.

## Files and settings

* `Play\ClassicForce.exe` is the dedicated game executable. `Play\classic.log` records the latest manual session.
* `Play\tekken-force.ini` contains camera pullback and Classic progress. Progress values 0–3 count keys. Value 4 records the Doctor defeat. The supplied play profile starts at zero. A stage retry cannot issue a second key.
* `Play\settings.ini` controls display and keyboard settings. The starting window is 1280 × 720. The 72% camera pullback accommodates the expanded combat lane.
* `Play\profile` holds the private TTT2 profile and saves. QA uses separate profiles in `QA`.
* [Port notes](PORT-NOTES.md) cover the original data, changes and differences. [Verification](VERIFICATION.md) covers the runs, captures, build and test commands.

Keep this folder local. It contains generated data and effects from your game files. The original Expanded installation, the TTT2 source checkout, game folder and previous play profiles are separate.
