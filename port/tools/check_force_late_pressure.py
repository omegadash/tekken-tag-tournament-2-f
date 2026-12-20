"""Measure M14.4 late encounters in a gameplay trace, including retries.

Use --outside for a continuous excursion by one post-entry opponent.
Use --wake to require a completed floor-to-walk-to-strike sample.
A projected torso is a framing proxy. The last command is a candidate
source of damage, not proof of which native hitbox connected.
"""
import argparse
import json
from itertools import groupby
from pathlib import Path

from check_force_pair import attacker_in_frame, require


def measure(rows):
    previous = last = wake = None
    streaks = {}
    longest = outside = strikes = drops = ground = 0
    windows, launches, review = [], [], []
    grounded = early = False
    overlap = attack_returns = 0
    ko_samples = []
    trades = []
    for r in rows:
        t, enemies = r["tick"], r["enemies"]
        if previous:
            require(t == previous["tick"] + 1, f"{t} trace gap")
        if r["posture"] in (12, 14, 20):
            if wake != "down":
                grounded = early = False
            if r["posture"] == 12 and not grounded:
                ground += 1
                grounded = True
            wake = "down"
        elif wake == "down" and r["canWalk"] and not r["down"]:
            wake = None if early else t
        elif wake == "down" and r["posture"] == 1 and 0 < r.get("shapes", 0) <= 4:
            # An actual buffered attack may bypass neutral. Keep these
            # samples out of the walk-to-strike metric.
            attack_returns += 1
            wake = None

        # Reset on re-entry, removal, slot reuse or a return to frame.
        streaks = {(i, e["gen"]): streaks.get((i, e["gen"]), 0) + 1
                   for i, e in enumerate(enemies)
                   if e["live"] and not e["entry"] and not e["inFrame"]}
        if streaks:
            outside += 1
            longest = max(longest, max(streaks.values()))
        for i, e in enumerate(enemies):
            if e.get("autoRunAttack") and e["live"]:
                review.append((t, "automatic run attack", i))
            if r.get("wakeProtected") and (e.get("role") == "windup" or e["strike"] or e["sent"]):
                review.append((t, "attack during wake protection", i))
            if not (e["strike"] or e["sent"]):
                continue
            if i != r["owner"] or not e["live"] or e["entry"]:
                review.append((t, "ineligible strike", i))
            if r["down"] or wake == "down":
                early = True
                review.append((t, "strike before walking", i))
            elif wake is not None:
                (windows if grounded else launches).append(t - wake)
                wake = None
            strikes += 1
            last = (i, e["gen"], t)
        if previous and r["hp"] < previous["hp"]:
            drops += 1
            overlap += bool(streaks)
            if wake == "down":
                review.append((t, "damage before walking"))
            if not last or t - last[2] > 90 or enemies[last[0]]["gen"] != last[1]:
                review.append((t, "unattributed damage"))
            else:
                # TorsoInFrame returns false for every defeated body.
                # Report lethal samples separately, using the last living
                # player sample and current attacker for the framing check.
                if not r["hp"]:
                    ko_samples.append(t)
                player = r if r["hp"] else previous
                if not enemies[last[0]]["live"]:
                    trades.append(t)
                if not player["playerInFrame"] or not attacker_in_frame(previous, r, last[0]):
                    review.append((t, "possible offscreen hit", last[0]))
        previous = r
    return dict(outside=outside, longest=longest, strikes=strikes, drops=drops,
                drops_with_enemy_outside=overlap, lethal=ko_samples, attacker_ko=trades,
                floor=ground, attack_returns=attack_returns,
                walk_to_strike=windows, launch_only=launches, review=review)


def check(path, wave=None, outside=0, wake=False):
    results = []
    with path.open(encoding="utf-8") as stream:
        rows = (json.loads(line) for line in stream if line.strip())
        for key, group in groupby(rows, lambda r: (r["arena"], r["wave"], r["phase"])):
            arena, number, phase = key
            if phase != 0 or number < 3 or (wave and wave != number):
                continue
            result = measure(group)
            print(arena, number, json.dumps(result))
            results.append(result)
    require(results, "no matching fights")
    require(not any(x["review"] for x in results), "review flagged events")
    require(max(x["longest"] for x in results) >= outside, "insufficient continuous exposure")
    if wake:
        require(any(x["walk_to_strike"] for x in results), "missing completed floor recovery")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("trace", type=Path)
    parser.add_argument("--wave", type=int, choices=(3, 4, 5))
    parser.add_argument("--outside", type=int, default=0)
    parser.add_argument("--wake", action="store_true")
    args = parser.parse_args()
    check(args.trace, args.wave, args.outside, args.wake)
