# How the port works

[Classic 31 through 40](CLASSIC-40.md) measures movement, reactions and contact timing in nine soldier encounters and five duels. See [verification](VERIFICATION.md) for live runs.

- The attacker's clock and the right to start a move are separate. The late recovery of a missed Darkness jab can drain delay. It cannot make the body walkable, skip a partner lock or interrupt a native recovery. The retreat after crossing checks the previous missed string, turn, side, depth and range.
- The banked kick uses the stage basis. Clamp the proposed point before sweeping from the last accepted position. Preserve interruption on an invalid native frame, life change, changed actor or obstruction. Use `QA/Compare.py --reactions` to compare displacement, including the recovery tail.
- A pre-command turn for Heihachi can select the wrong move. Resolve the palm first, confirm the native animation, then apply the saved facing only during startup. An unconfirmed command must never inherit a previous turn.
- Keep the leg fit within the render pass. Validate both chains and the terminal links, compensate at each joint and restore every modified matrix. Check `[tf-armor]` for `limbs=4`. A different rig can retain the arm-only fit.
- Use separate reel directories to preserve earlier private manifests. The clipper checks an entire series for one executable hash and requires an ordered plan.

[Classic 21 through 30](CLASSIC-30.md) documents the changes in sustained attacks, paired movement, strike checks, command sequences, gate encounters, player movement, soldier rendering, camera, stage effects, HUD and validation.

- Keep actual movement and weapon reach separate from display adjustments. The lateral gait chooses a validated Combot walk. The underlying path determines displacement. The sleeve transform is scoped to the model draw on live soldiers. It compensates at the next joint and restores the local rows after drawing. A different parent chain or invalid matrix skips the adjustment.
- `QA/Smoke.ps1` can record the game window of its own QA process. It verifies window ownership and dimensions on each frame, stores frame times and sends a private MJPEG file to a local FFmpeg executable. Capture ends before game shutdown. The encoder may finish later. No microphone or desktop recording is used.
- `QA/Highlights.py` exports labeled clips and a chaptered reel. The JSON shot list identifies private Smoke folders. The renderer checks for long sample gaps, pins the executable across all clips and decodes the outputs before publishing them in the local Highlights folder. Keep the reel, source files and manifest out of Git.

[Classic 14 through 20](CLASSIC-20.md) compares all nine soldier openings and five gate fights. It covers guard and launch travel, the backward walk, target selection, camera framing, stage illustrations and transition sounds. See [verification](VERIFICATION.md) for the roster matrix and earned campaign.

[Classic 8 through 13](CLASSIC-13.md) covers the follow-up on partner spacing, guarded links, recovery, gate bosses, the Doctor, locked steps and the key route. See [VERIFICATION.md](VERIFICATION.md) for test coverage.

[Classic 7](CLASSIC-7.md) measures the approach, standing guard and both soldiers across nine encounters. See [Classic 6](CLASSIC-6.md) for the two launch reactions, committed follow-ups, running kick, Doctor entry and framing on falls. See [Classic 5](CLASSIC-5.md) for sustained pressure, guarded attacks, imported recovery and contact checks. See [Classic 4](CLASSIC-4.md) for shared attack timers, soldier move selection and recovery. [Classic 3](CLASSIC-3.md) covers movement and reactions. [Classic 2](CLASSIC-2.md) explains power matching and camera movement. The original design and first gameplay pass are recorded below.

The local Expanded 1.6.0 tree includes the US disc, generated executable code and optional guest additions. The Force encounter interpreter and event scripts load from Track 1. The host project already supplies TTT2 combat and camera hooks. This build combines the original campaign data with those hooks.

The branch starts from `0852db1eaec3ec63ea5663e75be55b2c44a58c81`. It uses the installed build tools, dependencies, existing generated PPC library and local game data. The new launcher starts the Force branch of the offline Practice loader. Its save paths, settings, logs and controller test files are private to this build.

## Imported data

[Import-Force.py](Import-Force.py) checks the US Track 1 and executable hashes before reading the data. It skips the 24-byte raw sector header and reads 2,048 payload bytes from each 2,352-byte sector. The generated `classic_scripts.h` stores 248 records including the four ending markers. The fifth fight has no scrolling script. The importer also checks four soldier IDs and their display labels before writing the local header. The rank tabs use the same KO seconds table as the simulation. Each life bar selects one of four pre-rendered strips. Slot reuse, death and boss transitions discard stale rank assignments.

| Chapter | Sector | Payload offset | Records | Boss HP | Clear points | Boss target | TTT2 arena |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| Backstreets | 253781 | 1300 | 83 | 130 | 5,000 | 40 s | 11 · Sakura Schoolyard |
| Badlands | 253879 | 1712 | 102 | 150 | 10,000 | 50 s | 5 · Arctic Dream |
| Darkness | 253957 | 160 | 23 | 170 | 15,000 | 60 s | 17 · Fallen Garden |
| Mishima Fortress | 253984 | 600 | 40 | 250 | 20,000 | — | 15 · Naraku |
| Underground | — | — | — | 250 | 0 | — | 17 · Fallen Garden |

Open arenas accommodate long, uninterrupted travel. Underground uses the same lower garden as Darkness because the Heavenly Garden foreground obscured both fighters in live captures. Chapter four and the Doctor encounter still use distinct arenas and a normal loading transition. Arena names above describe the selected TTT2 backgrounds. Stage titles, scripted event order, locked sections, rear attacks, chicken locations, health tables, boss routes and award values come from the local reference files.

### Encounter rules

The US Force overlay starts at sector 251497, mapped to 0x800B0548. [tekken_force_stage.h](port/src/runtime/kernel/tekken_force_stage.h) interprets the event stream once per simulation tick. Event 0 sets the camera mode, 1 attempts a regular entry, 2 starts a sequence, 3 waits for removals, 4 places chicken and 6 begins a boss encounter. The scripts preserve equal-X ordering and the late pickup with a smaller trigger in Darkness. Each stage can have two ordinary enemies at a time. If both slots are occupied, ordinary spawn attempts can pass without creating another enemy. Automatic sequences wait for a free slot. The number of KOs therefore depends on player movement and speed.

The normal camera scrolls right. It adjusts pitch with player depth during both advance and locked encounters. See [the gameplay comparison](PARITY.md) for measurements and limits. At locked gates the screen holds still until the required number of removals or a full clear. For boss fights the camera follows in both directions within 5,000 units of its starting point. Expanded's 16:9 limits add 915 units to each side. The game uses the TTT2 camera lens and floor axes.

Life starts at 130 on each stage. The first stage starts at 3,600 simulation frames, and Underground has a separate 3,600-frame clock. Ordinary enemy HP ranges from 15 to 40. KO time uses the imported 2/4/6/8-second rank table, rounds the fractional counter to 59 frames, and caps at 5,940 frames. Chicken heals up to 50 HP inside a 500-unit box on each axis. At most two pieces remain active. The player receives the stage award at result tick 30, remaining whole HP × 100 at tick 60 and the unused boss target time at tick 120. The next stage carries the score and clock. A retry restores that stage's entry score and time.

[Boss selection](port/src/runtime/kernel/classic_boss.h) uses 92 original character and outfit routes plus 19 Expanded route rows. The committed TTT2 model determines the character. The loader retains that model through transfers. Forest Law represents Tekken 3 Law. Marshall can use the same route. JACK-6 stands in for Gun Jack. Separate TTT2 slots handle Panda and Tiger. A missing guest or boss falls back to Jin's route for the affected stage. For example, Expanded gives Jun a Devil opponent in Darkness. The separate Devil identity is unavailable here, so Jun meets Hwoarang. The Underground fight uses Dr. Bosconovitch, TTT2 fighter 56.

The first three Fortress victories grant one key per run. When the run begins with three keys the Fortress clear opens Underground. A win there writes the completed state. The TTT2 roster remains independent of that flag. Expanded's optional all-unlocked state is ignored so a fresh player can earn the keys.

### Source references

| Local reference | What it established |
| --- | --- |
| `disc/SLUS_004.02` and `generated/SLUS_004.02_full_01.c` around line 24904 | Start clock formula and match initialization |
| `generated/SLUS_004.02_full_02.c` around line 2314 and `_15.c` around line 37507 | Stage refill and maximum life |
| `generated/SLUS_004.02_full_11.c` around lines 2429 and 18514 | Play area and credited hit damage |
| Overlay 0x800B1364, 0x800B0670, 0x800B0684, 0x800B06F4, 0x800B0708 | Event processing, KO time, rank HP, target times and stage bonuses |
| Overlay 0x800B3E44, 0x800B4F78, 0x800B5CF0 and 0x800B6378 | Pickup behavior, scrolling, key progression and boss table |
| `src/tekken3_ttt1_combat.c` near line 3087 and `dr/*/moveset/engine.json` | Expanded guest routes and fallback |
| `src/tekken3_widescreen_mod.c` near line 75 | Wider invisible walls |
| `src/tekken3_select_name.c` near line 50 and overlay calls 0x800B40D8, 0x800B41E4, 0x800B25A0 | ADPCM decoding and the seven sound cues |

The importer decodes the supplied pickup effect, delayed “Chicken!” voice and spoken digits 5 through 1. [classic_sound.h](port/src/runtime/kernel/classic_sound.h) mixes them into the front stereo channels of the local audio engine. A simulation tick counter triggers the voice 45 ticks after collection. No music was imported.

## Where play still differs

* Native TTT2 moves, collision, throws and knockdown animations determine the exchanges. The chapter and difficulty settings drive enemy delays and partner behavior. TTT2 reach, native attack startup and the move selection still differ. Combots stand in for Force soldiers. Their palettes depend on the actor slot. The original rank and entry data drive health, timing rewards and placement.
* The camera uses TTT2 geometry and projection. The HUD and pickup icon are drawn locally. The original stage models, soldier models and cinematics are absent.
* Confirmed contacts credit ten points per base power, including overkill. Positive timed damage awards twenty points per unit. Native actions without a contact or timed record use HP loss. TTT2 stops subsequent hits on a defeated target. Force uses the original damage rules with TTT2 hit locations, available move powers and reactions.
* The route uses the existing TTT2 difficulty selector, RB targeting, pause menu and stage retries. These conveniences change how a run can be recovered.
* Tested roster coverage is limited to the recorded playtests and host checks. Other fighter costumes, native interactions and very close camera-edge combat can vary.

The [Expanded license](Notices/Expanded-LICENSE.txt) and [third-party notices](Notices/Expanded-THIRD-PARTY-NOTICES.md) are included for local reference. Keep all generated game content and captures private.
