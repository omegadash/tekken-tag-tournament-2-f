"""Find M14.8 Jun interaction evidence in matched Force logs and traces.

The throw and reversal signatures are specific to the recorded Jun moves.
Inputs and HUD names need separate confirmation. A depth cancellation can
also involve lost range. A clean miss requires a full no-contact window.
"""
import argparse
from collections import defaultdict
from itertools import groupby
import json
from pathlib import Path
import re

from check_force_pair import require
from check_force_second_arena import attempts, pressure


CONTACT = re.compile(r"\[tf-contact\] \w+ attacker=(\w+) defender=(\w+) .*?tick=(\d+) ")
REQUIRED = {"boss_floor", "player_floor_vs_boss", "wake_kick_vs_boss",
            "throw", "reversal", "depth_cancel", "multi_damage", "miss"}


def contacts(lines):
    pairs = defaultdict(set)
    for line in lines:
        match = CONTACT.search(line)
        if match:
            pairs[int(match[3])].add((int(match[1], 16), int(match[2], 16)))
    return pairs


def same_actor(window, slot):
    first = window[0]["enemies"][slot]
    return all(e["id"] == first["id"] and e["gen"] == first["gen"] and
               e["live"] and not e["entry"]
               for e in (r["enemies"][slot] for r in window))


def impacts(before, row, pairs):
    """Count only damage backed by contact from outside the enemy roster."""
    ids = {e["id"] for e in row["enemies"]}
    hits = defaultdict(dict)
    for i, (old, e) in enumerate(zip(before["enemies"], row["enemies"])):
        if old["hp"] <= e["hp"] or not same_actor([before, row], i):
            continue
        for src, dst in pairs:
            if src and src not in ids and dst == e["id"]:
                hits[src][i] = old["hp"] - e["hp"]
    return list(hits.values())


def depth_cancel(before, row, slot):
    old, e = before["enemies"][slot], row["enemies"][slot]
    return (old["role"] == "windup" and old["timer"] == 1 and
            e["role"] == "approach" and not e["strike"] and not e["sent"] and
            row["motion"] == "step" and row["axes"][1] and any(row["accepted"]) and
            abs(e["depth"]) > 180 and abs(e["depth"]) > abs(old["depth"]))


def reversal(window, slot):
    # Jun catches an incoming strike, then deals three delayed damage pulses.
    if len(window) != 87 or not same_actor(window, slot):
        return False
    hp = [r["enemies"][slot]["hp"] for r in window]
    return (all(r["hp"] == window[0]["hp"] for r in window) and
            [(j, hp[j-1] - hp[j]) for j in range(1, len(hp)) if hp[j-1] != hp[j]]
            == [(28, 5), (60, 7), (86, 23)])


def evidence(rows, log):
    prone = floor = None
    for j, row in enumerate(rows):
        t = row["tick"]
        boss = row["wave"] == 5
        if row["posture"] == 13 and boss and row["hp"]:
            if prone is None:
                prone = j
            require(row["wakeProtected"], f"{t} unprotected prone player")
        elif prone is not None:
            if j - prone >= 120:
                yield "long_prone", (rows[prone]["tick"], j - prone)
            prone = None
        if row["posture"] == 12:
            if floor is None:
                floor = t
                if boss:
                    yield "player_floor_vs_boss", t
        elif row["canWalk"] or (floor is not None and t - floor > 60):
            floor = None
        if not j:
            continue
        before = rows[j-1]
        pairs = log.get(t, ())
        for hits in impacts(before, row, pairs):
            if len(hits) >= 2 and 0 < row["shapes"] <= 4:
                yield "multi_damage", (t, hits)
            if (boss and floor is not None and row["posture"] == 5
                    and 0 < row["shapes"] <= 4 and 1 in hits):
                yield "wake_kick_vs_boss", (floor, t, hits[1])
        for i, e in enumerate(row["enemies"]):
            if not e["live"] or e["entry"]:
                continue
            old = before["enemies"][i]
            if boss and i == 1 and e["posture"] == 12 and old["posture"] != 12:
                yield "boss_floor", t
            if depth_cancel(before, row, i):
                w = rows[j:j+26]
                if len(w) == 26 and same_actor([before] + w, i) and all(
                        r["hp"] == before["hp"] and not r["enemies"][i]["strike"]
                        and not r["enemies"][i]["sent"] for r in w):
                    yield "depth_cancel", (t, round(e["depth"], 2))
            if e["strike"] and j + 45 < len(rows):
                w = rows[j:j+46]
                if (same_actor(w, i) and w[1]["enemies"][i]["move"] != e["move"]
                        and all(not log.get(r["tick"]) and r["hp"] == row["hp"]
                                and r["enemies"][i]["hp"] == e["hp"] for r in w)
                        and all(r["enemies"][i]["move"] == w[1]["enemies"][i]["move"]
                                and r["enemies"][i]["frame"] == k
                                for k, r in enumerate(w[1:], 1))):
                    yield "miss", t
            if (any(src == e["id"] for src, _ in pairs) and j >= 10
                    and rows[j-10]["enemies"][i]["strike"]
                    and same_actor(rows[j-10:j+1], i) and reversal(rows[j:j+87], i)):
                yield "reversal", t
            if old["hp"] - e["hp"] == 35 and j >= 93:
                w = rows[j-93:j+1]
                if (same_actor(w, i) and any(dst == e["id"] for _, dst in log.get(t-93, ()))
                        and all(r["frame"] == r["enemies"][i]["frame"] == k
                                and r["enemies"][i]["posture"] == 12
                                for k, r in enumerate(w[1:], 1))):
                    yield "throw", (t-93, t)


def check(log_path, trace_path):
    with log_path.open(encoding="utf-8", errors="replace") as stream:
        log = contacts(stream)
    require(log, "missing contact diagnostics")
    with log_path.open(encoding="utf-8", errors="replace") as stream:
        players = {int(m[1]) for line in stream
                   if (m := re.search(r"\[tf-run\] arena=\d+ player=(\d+)", line))}
    require(players == {42}, "Jun run log required")
    found = defaultdict(list)
    with trace_path.open(encoding="utf-8") as stream:
        rows = (json.loads(line) for line in stream if line.strip())
        for _, batch in groupby(attempts(rows), lambda x: (x[1]["arena"], x[0])):
            fight = [r for _, r in batch if r["phase"] == 0]
            if not fight:
                continue
            stats = pressure(fight)
            require(not stats["review"], f"pressure review {stats['review'][:5]}")
            for name, detail in evidence(fight, log):
                found[name].append(detail)
    for name, items in sorted(found.items()):
        print(trace_path.name, name, len(items), items[:3])
    return set(found)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", nargs=2, action="append", type=Path, required=True,
                        metavar=("LOG", "TRACE"))
    args = parser.parse_args()
    seen = set()
    for paths in args.run:
        seen.update(check(*paths))
    require(REQUIRED <= seen, f"missing evidence {sorted(REQUIRED - seen)}")
    print("PASS Jun interaction coverage")
