# Classic Force handover

Resume on `tekken-force-classic` from M14.18 at 0852db1. Check the branch and working tree first. The original two-arena build remains on its own branch. Read CLASSIC-FORCE.md, PORT-NOTES.md, VERIFICATION.md and port/tools/tekken_force_roadmap.md.

## Rebuild and play

Use the private Windows toolchain with local game files. Run `python Import-Force.py` with the path to Tekken 3 Expanded 1.6.0 and its supported US disc. Run `.\Build.ps1` with the toolchain base folder. Use Play-Classic-Force.cmd, confirm the offline profile and choose TEKKEN FORCE. Existing keys and settings are preserved on rebuild. Use QA/Smoke.ps1 for isolated input tests.

## Current results

Four CTest targets and 73 inherited Python checks passed. The importer reproduced both local headers. The campaign tests check progression through three keys and completion. The Jun Normal replay on a fresh profile finished four stages at 127,450 points and saved key one. The strict verifier checked 17,819 ticks with no missing player torso samples. The earlier three-key replay defeated the Doctor and saved completion before the final camera adjustment and sound integration.

## Remaining work

Run the three-key route again on the final build. Check the camera near the edges, additional fighter and difficulty combinations, sound timing and scoring differences. Native TTT2 combat, AI and backgrounds remain. Combots stand in for soldiers. Some unavailable bosses use a fallback route. The original cinematics are absent.

Keep local generated headers, game files, builds, logs, screenshots, saves and private Git recovery bundles out of Git. Retain earlier milestone archives. Include a new documentation-only handover ZIP in each commit and verify the local recovery archive. Push or merge only with authorization.
