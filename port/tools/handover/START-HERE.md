# Classic 40

Continue on `tekken-force-classic` from this local milestone after Classic 30 at 5c0350a. See CLASSIC-FORCE.md for play, CLASSIC-40.md for comparisons, and VERIFICATION.md for testing.

## Build and run

Use your own US disc, Expanded 1.6.0 and TTT2 TU3 files. Generate the ignored headers with Import-Force.py, verify with --check, then run Build.ps1 and Play-Classic-Force.cmd. Use the private profiles created by QA/Smoke.ps1 for testing. Preserve the Play profile.

## Verified

- SHA-256 `9A3AA90ED7499C1475ADE30D9B6474FCCF0200EBBFAF1A041F6BC6DDF4C2137A`. Nine CTest targets, 121 Python tests and 770 attack power comparisons across 35 fighters passed.
- Nine Xiaoyu openings shared 7,250 ticks across Expanded, Classic 30 and Classic 40. Average longest-pause error fell to 13.89 ticks, time with both enemies close to 70 ticks and first partner command error to 8.29 ticks. Mean remaining health error rose to 14.00 HP. See the report for each measurement.
- Four gates and the Doctor were checked through 500 ticks. Heihachi landed four palms within one tick of the observed times with matching damage. The last palm needs the saved launch direction after move resolution. The Doctor's opening matches. Later probes and dives diverge.
- Jun earned three keys and cleared Underground with 147,540 points and 94 HP. All 17 clears used one build on Easy. Two Badlands retries. There was no damage during 5,999 protected ticks and both torsos projected into view at all 230 attack starts.
- One Normal stage clear, four roster openings, mixed controls, both depth steps, jab, forward jab, throw and six controlled attacks passed. VerifyControls.ps1 checks held back and the lock generation of the native attack. The human play experience remains untested.
- Ten private chapters plus the integrated silent reel are in Highlights/Classic-31-40. They show the cumulative build. Use --reactions with QA/Compare.py for player displacement. Keep the earlier reel separate.

## Next comparisons

Watch the moving Darkness pair after the jab, over-close pressure from the lead, the end of the sloped-wall slide, the Darkness boss's catch, and the Doctor's later sequence. Collect repeated trials and varied player inputs. Treat the visible armor and stage lighting as TU3 presentation choices. Keep the single attack owner and recovery protections intact.

Keep all recordings, saves, generated data and game files private. Preserve prior handovers, include an updated documentation-only ZIP with every commit and verify the private post-commit archive. Do not push or merge without authorization.
