"""Verify a single M14.11 wave-three diagnostic run, including later contact.

Counts skipped fallback queries, not prevented hits. An overlap test is
necessary but not sufficient for a side-view contact.
"""
import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path
import re

from check_force_alignment import audit
from check_force_interactions import impacts, same_actor
from check_force_pair import require
from check_force_recovery_reach import HIT
from check_force_second_arena import pressure


GATE = re.compile(r"\[tf-overlap\] tick=(\d+) defender=(\w+) selected=(\w+) "
                  r"gap=(\S+) allowance=(\d+) skip=([01])")
MODES = {"off": -1, "strict": 0, "10mm": 10}


def decisions(lines, allowance):
    gates = defaultdict(list)
    hits = defaultdict(set)
    retained = Counter()
    unlocked = set()
    for line in lines:
        match = GATE.search(line)
        if match:
            t, dst, target, gap, limit, skip = match.groups()
            gap = float(gap)
            dst, target = int(dst, 16), int(target, 16)
            require(int(limit) == allowance and target and dst != target, "wrong gate scope")
            # The diagnostic rounds to 0.001 mm.
            require(gap >= allowance - .001 if int(skip) else gap <= allowance + .001,
                    "wrong gap decision")
            gates[int(t), dst].append(bool(int(skip)))
            if "retained=1" in line:
                retained["post_ko_queries"] += 1
                retained["post_ko_skips"] += int(skip)
        match = HIT.search(line)
        if match:
            path, src, dst, _, tick, selected = match.groups()
            key = int(tick), int(dst, 16)
            hits[int(tick)].add((int(src, 16), key[1]))
            if path == "side" and not int(selected, 16) and key not in gates:
                unlocked.add(key)
            if path == "side" and key in gates:
                require(not gates[key][-1], "side hit after a skipped query")
    require(bool(gates) == (allowance >= 0), "missing or unexpected gate diagnostics")
    return gates, hits, retained, unlocked


def review_wave(rows, gates, hits, unlocked, counts):
    """Track repeat contacts only inside this attempt and wave."""
    late = []
    for j, row in enumerate(rows):
        t = row["tick"]
        if j and any(len(group) >= 2 for group in impacts(rows[j-1], row, hits[t])):
            counts["multi_ticks"] += 1
        for i, enemy in enumerate(row["enemies"]):
            key = t, enemy["id"]
            if key not in gates:
                continue
            counts["queries"] += len(gates[key])
            counts["skipped"] += sum(gates[key])
            if not all(gates[key]):
                continue
            for k in range(j+1, min(j+9, len(rows))):
                other = rows[k]
                if (not same_actor([row, other], i) or other["move"] != row["move"]
                        or other["frame"] < rows[k-1]["frame"]):
                    break
                if any(i in group for group in impacts(rows[k-1], other, hits[other["tick"]])):
                    late.append((t, i, other["tick"]))
                    if (other["tick"], enemy["id"]) in unlocked:
                        counts["unlocked_recontacts"] += 1
                    break
    return late


def check(log, trace, mode):
    allowance = MODES[mode]
    with log.open(encoding="utf-8", errors="replace") as stream:
        gates, hits, retained, unlocked = decisions(stream, allowance)
    with trace.open(encoding="utf-8") as stream:
        rows = [json.loads(line) for line in stream if line.strip()]
    require(rows and rows[-1]["phase"] == 1 and rows[-1]["score"] == 1200
            and all(r["wave"] == 3 for r in rows), "expected isolated wave-three clear")
    stats = pressure(rows)
    require(not stats["review"], f'pressure review {stats["review"][:5]}')
    rows_by_tick = {r["tick"]: r for r in rows}
    counts = retained.copy()
    for event in audit(log, trace):
        counts[event["path"]] += 1
        if event["path"] == "side" and allowance >= 0:
            key = event["tick"], rows_by_tick[event["tick"]]["enemies"][event["slot"]]["id"]
            require(key in gates and False in gates[key], "missing allowed query")
            require(event["projected"] <= allowance + .2, "projected gap exceeds allowance")
    late = review_wave(rows, gates, hits, unlocked, counts)
    require(counts["queries"] == sum(map(len, gates.values())), "unmatched query ticks")
    require(counts["multi_ticks"], "no simultaneous damage")
    print(mode, trace.name, dict(counts), "later same-move damage", sorted(set(late))[:8])
    require(not counts["unlocked_recontacts"], "review unlocked follow-through after a skip")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("trace", type=Path)
    parser.add_argument("--mode", choices=MODES, required=True)
    args = parser.parse_args()
    check(args.log, args.trace, args.mode)
