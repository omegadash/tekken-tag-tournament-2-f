"""Check a single uninterrupted two-arena Force gameplay trace."""
import argparse
import json
from itertools import groupby

from check_force_pair import attacker_in_frame, require


def check_wave(arena, wave, rows):
    label = f"{arena}/{wave}"
    first = rows[0]["tick"]
    base = (0 if arena == 46 else 4600) + (0, 200, 800, 2000, 3600)[wave-1]
    value = wave * 100 if wave < 5 else 1000
    expected = (2, 3, 4, 4, 1)[wave-1]
    sides = ({0: -1, 3: 1}, {0: -1, 2: 1, 3: 1}, {0: -1, 2: 1, 3: 1},
             {0: -1, 2: -1, 3: 1}, {1: 1})[wave-1]
    delays = {0: 90} if wave == 2 else {3: 72} if wave == 1 and arena == 46 else {}
    arrivals = {}
    generations = set()
    queued = attacker = None
    hits = strikes = 0
    previous = rows[0]
    require(rows[0]["score"] == base, f"{label} opening payout")
    for index, r in enumerate(rows):
        t = r["tick"] - first
        at = f"{label}+{t}"
        require(t == index, f"{at} gap in trace")
        require(r["score"] >= previous["score"] and (r["score"] - base) % value == 0,
                f"{at} unexpected payout")
        enemies = r["enemies"]
        require(sum(e["live"] for e in enemies) <= 3, f"{at} active limit")
        waiting = r["pendingSlots"]
        if r["replacementTicks"]:
            waiting |= r["replacement"]
            if queued is None:
                queued = t
                require(r["score"] == base + value, f"{at} expected first removal")
            require(r["replacementTicks"] == 42 - (t - queued), f"{at} countdown")
        for i, e in enumerate(enemies):
            if waiting & (1 << i):
                require(not e["live"] and i not in (r["owner"], r["target"]), f"{at} early slot {i}")
            if e["live"] and e["gen"] not in generations:
                generations.add(e["gen"])
                require(i in sides, f"{at} unexpected slot {i}")
                side = sides[i]
                if i in arrivals:
                    require(queued is not None and t == queued + 42 and
                            r["replacement"] == 1 << i, f"{at} invalid replacement")
                    side = -side
                else:
                    require(t == delays.get(i, 0), f"{at} entry timing {i}")
                require(side * e["along"] > 0, f"{at} wrong side {i}")
                arrivals.setdefault(i, []).append(t)
            if e["strike"] or e["sent"]:
                require(i == r["owner"] and not r["down"], f"{at} invalid strike {i}")
                attacker = i
                strikes += 1
        if r["hp"] < previous["hp"]:
            hits += 1
            require(attacker is not None and attacker_in_frame(previous, r, attacker) and
                    r["playerInFrame"], f"{at} review damage framing")
        previous = r
    require(arrivals.keys() == sides.keys() and len(generations) == expected, f"{label} roster")
    require(rows[-1]["phase"] == (2 if wave == 5 else 1) and
            rows[-1]["score"] == base + expected * value, f"{label} gate or payout")
    print(label, arrivals, "strikes", strikes, "HP drops", hits, "score", rows[-1]["score"])


def check(path):
    with open(path, encoding="utf-8") as file:
        rows = (json.loads(line) for line in file if line.strip())
        route = []
        for key, group in groupby(rows, lambda r: (r["arena"], r["wave"])):
            check_wave(*key, list(group))
            route.append(key)
        require(route == [(a, w) for a in (46, 15) for w in range(1, 6)], "incomplete route")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("trace")
    check(parser.parse_args().trace)
