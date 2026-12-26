# Building from source

For the **tekken-force-classic** branch, follow [Classic Force setup](CLASSIC-FORCE.md) first. Run the local importer before compiling this branch.

Most players just want the installer from [Releases](https://github.com/shihabal3amri/tekken-tag-tournament-2-pc/releases/latest).
This page is for developers.

This is a static recompilation, so building needs your own copy of the game too: the recompiled
C++ is generated on your machine from your `Default.xex` + Title Update 3, and is never stored in
this repository (neither is anything else from the disc or the updates).

## Requirements

- Visual Studio 2022 Build Tools (MSVC x64)
- LLVM/Clang (clang-cl)
- CMake + Ninja (the copies bundled with Visual Studio are fine)
- Python 3.10+ (Pillow for the image tools)

The scripts expect the checkout at `C:\ttt2` (a junction is fine: `mklink /J C:\ttt2 <checkout>`),
because some tools choke on spaces and parentheses in paths.

## Steps

1. **Your game files.** Put your disc's `Default.xex` at `re\Default.xex`, put your title updates in
   `Updates\`, and extract them to `re\extracted_tu\` with `python port\tools\stfs.py`.
2. **The recompiler.** Clone [XenonRecomp](https://github.com/hedge-dev/XenonRecomp) (`--recursive`)
   into `tools\XenonRecomp`, check out `ddd128b`, apply `tools\patches\XenonRecomp.patch`
   (`git apply`), and run `tools\build_xenonrecomp.cmd`.
3. **Generate the C++** (into `re\ppc\`):
   1. XenonAnalyse on the TU3-patched image, then `python port\tools\gen_missing_switches.py`
   2. `XenonRecomp re\recomp\tekken.toml tools\XenonRecomp\XenonUtils\ppc_context.h`
   3. `python port\tools\gen_missing_functions.py`, and re-run XenonRecomp until no `// ERROR`
      sites remain
   4. `python port\tools\debug_probes.py` (applies the runtime's generated-code patches)
   5. `python port\tools\check_recomp_acceptance.py`
   6. `python port\tools\gen_kernel_stubs.py`
4. **FFmpeg** n7.1 source in `tools\ffmpeg_dl\FFmpeg-n7.1`, configured as described at the top of
   `port\third_party\ffmpeg_xma\CMakeLists.txt` (XMA decoding only).
5. **Steamworks SDK** 1.65 in `tools\steamworks_sdk_165\sdk` (optional; without it the build has
   no Steam online).
6. **Build**: `tools\build_port.cmd build-o1 1 8 ON` (the game, `port\build-o1\tekken_recomp.exe`),
   then `tools\build_setup.cmd build-o1 8` (the installer, `port\build-o1\setup\ttt2_setup.exe`).
   How the installer works: [port/INSTALLER.md](port/INSTALLER.md).

## Running a development build

To run a build without regenerating the game files, install a release once and point the build
at it:

```
set TTT2_VFS_ROOT=<install folder>\game
port\build-o1\tekken_recomp.exe "<install folder>\game\tekken.img"
```

The development exe is a console program and logs to stderr; redirect it to a file
(`... > run.txt 2>&1`) for long runs. `TTT2_NET=loopback` keeps online play on this PC (two
instances, no Steam).

### Tekken Force test encounter

Add `--tekken-force` before the image path to put **Tekken Force Test** in the main menu's
top slot for that session. Choose one fighter. The route starts on Tulip Festival (46)
and continues to stage 15. Each arena has waves of 2, 3, 4 and 4 Combots followed by a
300 HP solo boss. The hidden selection flow draws a standard fighter and costume for
each arena. A retry preserves the draw. Returning to character select starts a new run.

- Three simultaneous Combot slots leave room for the hidden boss. In waves 3 and 4,
  the fourth Combot runs in after the first defeated model leaves the floor.
- Follow **GO** to the right for 4.5 metres after each wave. The bar under the
  arrow shows local progress. Hold Right to walk at 24 mm/tick. Hold **RB + Right**
  to run at 54 mm/tick with the native run animation. Double-tapping Right within
  250 ms and holding the second press also runs. Releasing Right, reversing,
  attacking or entering combat ends the sprint. A held RB carried through the
  gate must be released before another RB gesture. Combat keeps native dashes.
- Health carries across fights. Every third Combot drops a green health pickup.
  Move within 55 cm to recover up to 30 HP before the next encounter.
- Each Combot is worth 100 points times its wave number. The boss awards 1,000.
  Each arena pays 4,600 points. Player defeat takes priority on a simultaneous KO.
- At Tulip **Stage Clear**, release A and press A again to continue with the same fighter,
  score and remaining health plus 30 HP, capped at full. Stage 15 ends at **Run Clear**
  with 9,200 points.
- **Back/View + A** (keyboard **Backspace + A**) retries the current arena from wave 1
  with full health and its entry score (0 or 4,600). **Start** opens the native menu.

The D-pad, left stick, and default keyboard arrow keys use the same controls. While locked
onto an enemy, left/right use native Tekken forward/backward walking and move commands
along the line between the two fighters. Backward movement keeps the fighter facing the
selected enemy, including when that line is diagonal to the stage. Native walk entry and
loop animations own their root motion; target selection does not translate the player.
Double-tap up/down to step into the background/foreground around that enemy; hold the
second tap to keep walking. A single held up/down retains native jump/crouch after the
double-tap window. Fighters use stock walk animations. The Force HUD omits the round timer/infinity symbol
and the unused opponent-side electric decoration. Along-stage travel remains available;
foreground/background walking uses a 1.8 m band around the native Tulip starting floor.
The closer, steeper fixed view keeps depth travel from shrinking combat into the background.
The side camera follows
the player horizontally with a central dead zone. Arena walking and settled combat
movement drive tracking; one-frame native root spikes and depth travel do not.
Horizontal follow commits after
the native pose update. The inner band extends 700 mm either side of centre. Settled
combat can hold to 1,050 mm before releasing back to the inner band. Ordinary follow
is limited to 48 mm/tick. Four consecutive approved forward sprint steps above that
speed enable up to 62 mm/tick with braking near the gate. A sustained locked pursuit
can reach 120 mm/tick after eight qualifying steps. Acceleration limits are 1.5, 4.5
and 6 mm/tick² respectively. Both native publications reuse the committed view.

Enemies enter from different off-screen positions using Combot's native run animation, then
focus on the player. Several opponents can close together. Support fighters choose
reachable positions around occupied space. One enemy owns strike permission at a time. Attack turns rotate after
the strike and recovery, or pass on if the attacker is
interrupted or defeated. Initial strikes and delayed commands recheck side, depth
(within 180 mm), reach or direct body contact, and the participants’ state. Step
across the floor during windup to evade.
Tap **RB** to cycle living opponents. The gold chevron follows the corrected
body position and the matching health gauge lights up. The selection stays on
that fighter until you cycle, release or lose the target. Hold **RB** for 300 ms
to move freely in eight directions. Release RB to stay free, then tap it to
lock onto the nearest living opponent. Initial acquisition and reacquisition
after a KO weigh approach, facing, input and recent contact. Cycling during
a move waits for a safe turn. A held depth step keeps its initial axis.
A replacement cannot inherit the previous slot’s lock. Facing, animation and
pose processing share the selected fighter while steering or attacking.
The native head turn also reads a temporary opponent during the second model
update. Releasing RB into free movement disables that override. Native reactions,
prolonged attack turns and paired animations can still face away from the lock.
For a committed single-button strike with native attack shapes, a residual
body overlap can shorten the displayed pose after the defender reaches its
limit. The visual adjustment is capped at 120 mm. Walk carry uses the
pre-adjustment sweep. Chords are excluded from the extra correction.
The left stick and D-pad retain native directional command
history. Directional attacks and command sequences use the fighter's left/right facing,
including when the fighter faces diagonally. Directions with attack buttons retain their
native move commands immediately. Melee checks keep native hit timing,
height and reach, with a side-view query extending coverage around the target.
With Jun, try
**X** for a jab and **A + B** for a knockdown on an Xbox controller. The default keyboard
equivalents are **Z** and **A + S**. **A** also performs a wake-up kick when your fighter has
landed after a knockdown. The player's life bar is at the top. Each Combot has its own smaller
native Tekken-style bar at the bottom, using the same frame and gradient artwork as the player.
The green CPU label is hidden. An enemy's empty bar clears when it leaves the floor after a knockout.
Reset restores the current stage checkpoint.

The mode creates **tekken-force.ini beside the executable** on first use:

~~~ini
[Camera]
PullbackPercent=50
~~~

This adds 50% to the mode's base camera eye-to-target distance. Use 0 for that distance,
100 for twice the distance, or any percentage from 0 through 200. Invalid values use 50;
numeric values outside the range are clamped. Edit the file and reset the encounter to
apply it without rebuilding. The camera follows the player at every setting. A development
launch can select a different file with TTT2_TF_CONFIG. Regular TTT2 does not read this config.

The encounter starts with **Position Settings → Battle Position → Default Position** enabled.
Hold **Back/View** and tap **A** on an Xbox controller to reset all fighters. With the stock
keyboard bindings, hold **Backspace** and tap the letter **A**. The game shows **Back + A Position**
at the lower left when reset is available. Launch without `--tekken-force` for the regular main menu.

Both host suites run without game assets once configured. From the build directory run

~~~powershell
cmake --build . --target tekken_force_controls_test tekken_force_camera_test
ctest -R '^tekken_force_(controls|camera)$' --output-on-failure --no-tests=error
~~~

See the [Force plan and acceptance record](port/tools/tekken_force_roadmap.md) for outstanding checks.

### Camera diagnosis

Launch a development session with `TTT2_TF_CAMERA=stationary` to disable follow and
freeze the native view, projection and combined matrix at the initial arena view.
This diagnostic keeps the camera fixed through movement, combat, targeting and reset.
Restart the process to leave the diagnostic or change its initial framing.
`TTT2_TF_CAMERA=legacy` retains the previous two-axis raw-root follow for controlled
comparison. Leave this variable unset for the corrected horizontal follow.

Optional `TTT2_TF_CAMERA_TRACE=<absolute JSONL path>` records raw root/pose positions
for follow-timing correlation, final native camera publications, and the actual c8-c11 vertex
constants consumed by each distinct draw matrix/shader per rendered frame. It does
not replace renderer constants. Trace files and captures are local diagnostics and
must not be committed. Ordinary launches leave both environment variables unset.

Tekken Force uses strict projected overlap by default for player attacks
against a secondary opponent after a native miss. A positive gap skips the
side-view retry. Touching volumes still qualify for testing. The primary
target and native hits keep their existing paths. For comparisons set
`TTT2_TF_SECONDARY_OVERLAP` before launch to `off` for the old fallback or
`10mm` for a 10 mm allowance. Unset, empty, `strict` and unknown values
all select zero allowance. Restart the process when changing modes.

For a private M14.16 reach capture also set `TTT2_TF_LOOK_TRACE=1` and
`TTT2_TF_REACH_TRACE` to a separate new filename. Use a fresh path for
each launch. Existing files are never overwritten. The trace records the
original player collision segments and hurt volumes before the native call.
Pose lines give the model tick, fighter in hex, move address, frame and
joint-index/X/Y/Z groups. Use the final publication per actor and tick.
Leave these variables unset for normal play. The offline Jun checker uses
the specific M14.15 and M14.16 recordings described in the handover.

For M14.17 also set `TTT2_TF_CAMERA_TRACE` to a new JSONL path and
`TTT2_TF_REACH_FRAMES` to a new empty directory named `frames` beside
the traces. Keep the hardware renderer enabled. Use the same prefix for
`.log` (stderr), `.jsonl` (gameplay), `.reach` and `.camera`. Use one
directory per launch. Reserve 4 GB per run. Up to 900 front-buffer reads
are attempted during posture 26, frames 20 through 36. Readback can affect
timing. Leave capture switches unset for ordinary play.

Run `python -B port/tools/check_force_reach_frames.py PREFIX --review`
after exit. It requires a strict Jun trial with damaging secondary kicks
and enough camera motion to measure timing. Open the local `review.html`
next to the traces. Keep the page and its frames together and private.
The filename pose tag identifies the publication before swap, not necessarily
the displayed pose. Use the measured offset and verify the draw constants.
Only a final unterminated camera or joint record may be ignored, with a
notice. An incomplete three-frame window cannot count as evidence.

For M14.18 reuse those captures and add `--segments` to the frame checker.
It includes the long zero-damage controls. With `--review` it writes a
new private `segments.html` beside the frames directory. Append a tick
fragment such as `#4899` to open the corresponding event. The middle
frame shows both original attack segments. Each row measures native,
strict and reconstructed side-view gaps in mm. A dash means no shared
height. The last three rows test alternate links offline. The projected
shin and foot gap and full-body gap in pixels use sampled spheres.
Treat the side-view estimates as approximate because logged facing
angles are rounded. A logged hit with the ankle sweep entirely above
every hurt volume requires the second segment regardless of facing.
No runtime changes or new capture flags are required.

For local gameplay measurements set `TTT2_TF_GAMEPLAY_TRACE` to a separate, new
absolute JSONL filename and `TTT2_TF_DIAG=1` for contact and stage events on stderr.
The gameplay writer records one row per committed tick. Pair visible positions by
`poseTick`, typically one earlier than `tick`. Request and accepted vectors measure
host steering in floor coordinates. Join `animationTarget` and `poseTarget` to the
selected enemy ID on `animationTick`. The permanent `link` may still point to a
roster fighter during a temporary binding. For contact analysis use the `cores`
from the row whose tick equals the displayed `poseTick`. Each array describes
the upper body then pelvis as X/Z offsets, radius and height. Check matching
generations across samples. The same-row `coreOverlap` estimate mixes the current
spheres with the previous displayed positions. The `marker` coordinates are
normalised and zero when hidden. Native travel must be measured from the root
and pose records. The camera trace’s target is the look-at point. The gameplay trace’s
target is the selected slot, with -1 for no selection. Camera modes 0–4 mean walk,
GO, pursuit, hold and recovery. Use fresh paths per launch and unset diagnostic
variables for normal play. Both writers truncate on open.

The extra `sweptPose` is the player position immediately before attack clearance,
in the same phase as `visible`. The fields `single`, `shapes` and `posture` refer
to the current tick. With gameplay tracing enabled, `[tf-look]` reports tick,
saved opponent, temporary opponent (zero when skipped) and restored opponent.
For a short diagnosis set `TTT2_TF_LOOK_TRACE=1` for joint 5 or `2` for joints
0, 2, 4, 5, 74 and 106. Use the last pass-1 sample of each tick to include
any later walk publication. Check the parent chain and forward axis for
each character. The extra trace also logs the following horizontal pairs
in millimetres in the model pass.

- `[tf-model]` gives tick, original player matrix X/Z, swept and corrected
  X/Z, then joint 0 world X/Z when the scoped player floor was applied.
- `[tf-stance]`, `[tf-idle]` and `[tf-travel]` use the same format for
  uncommitted standing moves, neutral and GO sprints, respectively.
- `[tf-air]` reports tick, fighter address, posture, native move, frame,
  floor applied (0 or 1), original matrix X/Z and published joint 0 Y.
  The original matrix fields are zero if no correction was applied.
  Includes downed states, launch recovery and the next transition.
- `[tf-walk-recovery]` uses the player matrix format while a standing
  attack returns to walking or neutral. `[tf-walk-final]` gives tick,
  accepted walk X/Z and the swept X/Z reused in the late publication.
  Compare with the final joint 0 for the same tick. The attack pose can
  differ from the root while the model follows a clear path around a crowd.
- `[tf-exit-stride]` gives tick, held horizontal direction, signed
  target distance, the native first step and the step offered to the
  contact sweep in camera-right millimetres. The last two can differ
  when returning from a turning attack into pursuit. Use the final
  joint position for actual movement. Check transitions after a KO
  separately because a dash can begin before the new lock exists.
- `[tf-draw]` gives pose tick, actor index (0 for the player), native
  X/Z and the accepted X/Z supplied to the skin update. This call runs
  in the following battle tick. Compare it with the last joint 0 of the
  recorded pose tick. Ignore interrupted, retired and reset actors.
- `[tf-bind]` records tick, fighter, move name and frame for Miguel's X+A
  spin. `[tf-arm]` adds joint index, parent and world X/Y/Z for selected
  upper body joints and the pelvis. Match both sides by tick and move frame.
- `[tf-limb]` records tick, fighter address, joint, parent and world X/Y/Z
  during paired posture at trace level 2. Use joints 7–9 and 11–13 for
  arms, 14–19 for legs, 20–21 for feet and 81/96 for the hands. The
  head is 74. Compare the same tick across all actors. Report deliberate
  grip and interrupting attack contact separately from an idle guard.
- `[tf-grip-draw]` records the displayed pose tick, Miguel's fighter
  address, joint, paired move frame and world X/Y/Z after the skin pass.
  Match tick, fighter and frame to `[tf-bind]`. Use the recorded
  replacements for the reaching arm (11–13 and 96), the supporting
  arm (7–9 and 81) or both. Keep `[tf-limb]` values everywhere else.
  The reaching sleeve uses 24 and 41 at the elbow and wrist, 39 and
  40 at the midpoints. The supporting sleeve uses 23 and 35 at the
  elbow and wrist, 33 and 34 at the midpoints. The hand can turn
  while its wrist-to-palm distance stays fixed. A hit that changes
  life cancels the saved correction before drawing.
- `[tf-grip-core]` records tick, fighter address, joint index, move name
  and displayed X/Y/Z. During the spin compare joints 0 and 4 of the
  player, held actor and each bystander on that same tick. A disabled
  pelvis sphere can leave the entire lunge inside the native torso
  offset. Use these joint samples to avoid counting the lunge twice.
- `[tf-grip-entry]` gives tick, actor index, move frame, raw X/Z and the
  entrance position before body clearance. `[tf-grip-shift]` gives tick,
  actor index and the total X/Z correction for that bystander.
- `[tf-grip-break]` gives tick, actor index, move name and X/Z pairs for
  the last displayed, native and final positions after an interruption.
- `[tf-walk-stop]` gives the tick and earlier direction if the input
  went neutral between steering and the committed gameplay sample.
- `[tf-rise-root]` compares the original, displayed and accepted X/Z at
  get-up. For stops, compare both the gameplay root and final joint 0
  with the last held tick until a new input, damage or encounter reset.
- `[tf-rise-step]` reports tick, walk X/Z and the displayed X/Z clipped
  against a fresh opponent pose. This includes strides and guards beside
  the target as well as launches and recovery. Check the last player joint 0.
- For Miguel's `Mt_rpk_n` match `[tf-bind]` to the final player joint 0.
  Measure from frame 66 through the first walking or idle step. The
  independent movement sweep starts at frame 72. Check each live bystander
  and skip new generations, damage interruptions and incomplete throws.
- `[tf-floor]` gives tick, fighter address, solved X/Z and final joint 0
  world X/Z for each fresh living actor after the extra model pass.

Check both actors. The earlier animation sweep alone can miss a stride
resampled during model publication. Compare same-tick cores with the
following record's pose only when both pose ticks and generations match.
Skip reloaded or incomplete records. Keep the joint trace off for manual play.

The Milestone 9 camera isolation and acceptance evidence is recorded in
[the camera diagnosis notes](port/tools/tekken_force_camera_notes.md). See the current plan for the M12
comparison and remaining controller checks.
The subsequent bounded-depth visibility pass is documented in
[the visibility notes](port/tools/tekken_force_visibility_notes.md).
