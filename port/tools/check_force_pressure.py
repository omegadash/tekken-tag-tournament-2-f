"""Audit an uninterrupted M14.3 gameplay trace. Damage attribution uses
the latest strike command and projected torso positions, not hitboxes.
"""
import argparse
import json
from pathlib import Path

from check_force_pair import attacker_in_frame, require


def check(path, wake_test=False, red_test=False):
    prev = last = wake = None
    strikes = drops = downs = 0
    red = {}
    unseen = outside = 0
    early_windups = attack_returns = 0
    winding = False
    windows = []
    launch_windows = []
    grounded = False
    with path.open(encoding="utf-8") as f:
        for line in f:
            r = json.loads(line)
            tick = r["tick"]
            enemies = r["enemies"]
            if prev and (r["arena"], r["wave"]) != (prev["arena"], prev["wave"]):
                prev = last = wake = None
            if prev:
                require(tick == prev["tick"] + 1, f"{tick} trace gap")
            # Posture 25 is also used by ordinary jumps. Count confirmed
            # floor contact (12), then wait through the get-up (14).
            if r["posture"] in (12, 14, 20):
                if wake != "down":
                    grounded = winding = False
                if r["posture"] == 12 and not grounded:
                    downs += 1
                    grounded = True
                wake = "down"
            elif wake == "down" and r["canWalk"] and not r["down"]:
                wake = tick
            elif (wake == "down" and r.get("wakeProtected") == 0
                  and r["posture"] == 1 and 0 < r.get("shapes", 0) <= 4):
                # M14.5 can leave get-up directly into a buffered attack.
                wake = None
                attack_returns += 1
            if wake == "down" and not winding and any(e["role"] == "windup" for e in enemies):
                winding = True
                early_windups += 1
            for i, e in enumerate(enemies):
                if e["strike"] or e["sent"]:
                    require(r["owner"] == i and e["live"], f"{tick} non-owner strike")
                    require(not r["down"] and wake != "down", f"{tick} strike before recovery")
                    if wake is not None:
                        (windows if grounded else launch_windows).append(tick - wake)
                        wake = None
                    last = (i, e["gen"], tick)
                    strikes += 1
            if any(e["live"] and not e["inFrame"] for e in enemies):
                unseen += 1
                if any(e["live"] and not e["entry"] and not e["inFrame"] for e in enemies):
                    outside += 1
            if prev and r["hp"] < prev["hp"]:
                drops += 1
                require(wake != "down", f"{tick} damage before wake-up")
                require(last is not None, f"{tick} damage without strike")
                i, gen, start = last
                require(enemies[i]["gen"] == gen and tick - start <= 90,
                        f"{tick} uncertain attacker")
                require(r["playerInFrame"] and attacker_in_frame(prev, r, i),
                        f"{tick} possible offscreen hit by {i}")
            extra = enemies[3]
            if extra["koTicks"]:
                key = (r["arena"], extra["gen"])
                if extra["onStage"]:
                    require(key not in red, f"{tick} removed red actor returned")
                    held = 0
                    if prev:
                        old = prev["enemies"][3]
                        if old["koTicks"] and old["gen"] == extra["gen"] and (
                                old["move"], old["frame"]) == (extra["move"], extra["frame"]):
                            held = old["held"] + 1
                    extra["held"] = held
                    require(held < 6, f"{tick} stalled red KO")
                else:
                    red.setdefault(key, extra["koTicks"])
            prev = r
    print(path.name, "strikes", strikes, "HP drops", drops, "down episodes", downs,
          "outside ticks", unseen, "outside after entry", outside, "early windups", early_windups,
          "attack returns", attack_returns,
          "walk-to-strike", windows, "launch only", launch_windows, "red removal ticks", list(red.values()))
    require(strikes or red_test, "no pressure samples")
    if wake_test:
        require(drops and windows and min(windows) > 0, "need damage and a completed wake-up")
    if red_test:
        require(red, "need a completed red KO")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("trace", type=Path)
    parser.add_argument("--wake", action="store_true")
    parser.add_argument("--red", action="store_true")
    args = parser.parse_args()
    check(args.trace, args.wake, args.red)
