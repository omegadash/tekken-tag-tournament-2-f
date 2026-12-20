"""Measure a Tulip opening and its retries from TTT2_TF_GAMEPLAY_TRACE.

Use a hands-off opening followed by Retry Stage and a clear into wave two.
For a pressure trial step into windups and pass --require-damage.
Framing uses the projected torso inside the HUD-safe rectangle. It cannot
detect occlusion. Damage is attributed to the most recent strike command,
not to a native hitbox. Wake-up ends at the first walkable sample.
"""
import argparse
import json
from itertools import groupby
from pathlib import Path


def require(ok, message):
    if not ok:
        raise ValueError(message)


def attacker_in_frame(previous, current, slot):
    """A simultaneous KO loses its projection even if the hit was visible."""
    enemy = current["enemies"][slot]
    if enemy["live"]:
        return bool(enemy["inFrame"])
    before = previous["enemies"][slot]
    return (current["tick"] == previous["tick"] + 1 and enemy.get("hp") == 0
            and before["live"] and before["gen"] == enemy["gen"] and bool(before["inFrame"]))


def openings(path):
    with path.open(encoding="utf-8") as f:
        rows = (json.loads(line) for line in f if line.strip())
        for key, group in groupby(rows, lambda r: (r["arena"], r["wave"], r["enemies"][0]["gen"])):
            if key[:2] == (46, 1) and key[2]:
                yield list(group)


def measure(rows):
    start = rows[0]["tick"]
    release = wake = last_strike = None
    hit = None
    after_hit = []
    support = []
    handoffs, windows, damage, strikes = [], [], [], []
    arrival = None
    previous = rows[0]
    for r in rows:
        tick = r["tick"] - start
        enemies = r["enemies"]
        owner = r["owner"]
        partner = enemies[3]
        if partner["live"] and arrival is None:
            arrival = tick
        require(r["entryTicks"] == max(0, 72-tick), f"{start}+{tick}: incorrect countdown")
        if tick < 72:
            require(not partner["live"] and r["target"] != 3 and owner != 3,
                    f"{start}+{tick}: pending slot participated early")
        if partner["role"] == "support":
            support.append((tick, round(partner["range"])))
        if previous["owner"] == 0 and owner == -1 and previous["enemies"][0]["role"] == "recovery":
            release = tick
        if owner >= 0 and release is not None:
            if owner == 3:
                handoffs.append((release, tick, tick-release))
            release = None
        if r["down"]:
            wake = "down"
        elif wake == "down" and r["canWalk"]:
            wake = tick
        if hit == "stunned" and r["canWalk"] and not r["down"]:
            hit = tick
        for slot, e in enumerate(enemies):
            if e["strike"] or e["sent"]:
                require(owner == slot and not r["down"], f"{start}+{tick}: invalid attacker {slot}")
                last_strike = slot
                strikes.append((tick, slot))
                if hit is not None:
                    after_hit.append(0 if hit == "stunned" else tick-hit)
                    hit = None
                if isinstance(wake, int):
                    windows.append(tick-wake)
                    wake = None
        if r["hp"] < previous["hp"]:
            hit = "stunned"
            framed = None if last_strike is None else bool(attacker_in_frame(previous, r, last_strike)
                                                           and r["playerInFrame"])
            damage.append((tick, previous["hp"]-r["hp"], last_strike, framed))
        previous = r
    require(arrival == 72, f"{start}: partner entered at {arrival}, expected 72")
    cleared = any(r["phase"] == 1 and r["score"] == 200 for r in rows)
    return dict(start=start, arrival=arrival, support_ticks=len(support),
                first_support=support[0] if support else None, handoffs=handoffs,
                strikes=strikes, damage=damage, wake_to_strike=windows, walk_to_strike=after_hit, cleared=cleared)


def check(path, require_damage=False):
    results = [measure(rows) for rows in openings(path)]
    for result in results:
        print(json.dumps(result))
    require(len(results) >= 2, "missing retry")
    require(any(r["handoffs"] and r["support_ticks"] for r in results), "no support or recovery handoff")
    require(any(r["cleared"] for r in results), "missing 200-point gate")
    if require_damage:
        require(any(r["damage"] for r in results), "no damage sample")
    require(all(d[-1] for r in results for d in r["damage"]), "check unframed or unattributed damage")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("trace", type=Path)
    parser.add_argument("--require-damage", action="store_true")
    args = parser.parse_args()
    check(args.trace, args.require_damage)
