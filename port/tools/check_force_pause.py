"""Check the two M13.3 pause replays described in handover/START-HERE.md.

Requires TTT2_TF_DIAG=1 and TTT2_TF_SELDIAG=1. Verify the visible grid
and main menu separately. These events only show the transition requests.
"""
import argparse
from pathlib import Path
import re


def check(path, campaign):
    events = []
    with path.open(encoding="utf-8", errors="replace") as log:
        for line in log:
            if "return to select timed out" in line or "[tf-select] gave up" in line:
                raise ValueError(f"{path}: transition failed")
            if line.startswith("[tf-run]"):
                entry = re.search(r"arena=(\d+) player=(\d+) score=(\d+) life=(\d+)/(\d+)", line)
                arena, player, score, life, full = map(int, entry.groups())
            if line.startswith("[tf-pace]"):
                level = int(line.split("level=")[1].split()[0])
                events.append(("spawn", arena, player, score, life, full, level))
            if line.startswith("[tf-pause] action="):
                action, chosen = map(int, re.findall(r"\d+", line))
                events.append(("action", action, chosen))
    if campaign:
        # Allow earlier attempts, but require the stage-two checkpoints in sequence.
        entries = [i for i, e in enumerate(events) if e[:2] == ("spawn", 15)]
        if len(entries) != 2:
            raise ValueError(f"{path}: expected stage-two entry and one retry")
        events = events[entries[0]:]
        _, _, fighter, _, life, full, level = events[0]
        if not 0 < life <= full:
            raise ValueError(f"{path}: invalid carried life")
        expected = [
            ("spawn", 15, fighter, 4600, life, full, level),
            ("action", 1, level),
            ("spawn", 15, fighter, 4600, full, full, level),
            ("action", 0, level),
            ("spawn", 46, fighter, 0, full, full, level),
        ]
    else:
        # Miguel, Normal -> Hard, retry both ways, resume twice, choose Jun, exit.
        hard = ("spawn", 46, 36, 0, 180, 180, 2)
        expected = [
            ("spawn", 46, 36, 0, 180, 180, 1),
            ("action", 3, 2), ("action", 1, 2), hard, ("action", 0, 2), hard,
            ("action", 5, 2), ("action", 5, 2), ("action", 2, 2),
            ("spawn", 46, 42, 0, 180, 180, 1), ("action", 4, 1),
        ]
    if events != expected:
        raise ValueError(f"{path}: unexpected pause sequence {events!r}")
    print(f"PASS {path.name}: {len(events)} pause and spawn events")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("--campaign", action="store_true")
    args = parser.parse_args()
    check(args.log, args.campaign)
