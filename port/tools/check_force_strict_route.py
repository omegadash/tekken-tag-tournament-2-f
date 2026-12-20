"""Check a Very Hard route on a production build with strict secondary overlap.

Use a fresh log and its matching gameplay trace. Confirm the environment was
unset at launch separately. Runtime diagnostics record the effective allowance.
"""
import argparse
from collections import Counter, defaultdict
from itertools import groupby
from pathlib import Path

from check_force_interactions import depth_cancel, impacts
from check_force_loading import check as check_loading
from check_force_overlap import GATE, decisions, review_wave
from check_force_overlap_campaigns import arena_attempts, stream_rows, verify_route
from check_force_pair import require
from check_force_recovery_reach import HIT


def depth_steps(rows):
    """Measure continuous accepted steps along the stage depth axis."""
    def direction(row):
        dz = row["accepted"][1]
        if row["motion"] == "step" and row["axes"][1] and dz:
            return 1 if dz > 0 else -1
        return 0

    for sign, group in groupby(rows, direction):
        if sign:
            step = list(group)
            # Use the same interval for accepted movement and observed roots.
            distance = (step[-1]["root"][1] - step[0]["root"][1]) * sign
            accepted = sum(r["accepted"][1] * sign for r in step[1:])
            if min(distance, accepted) > 0:
                yield step[0]["tick"], sign, min(distance, accepted)


def single_owner(row):
    actors = [i for i, e in enumerate(row["enemies"]) if e["strike"] or e["sent"]]
    require(not actors or actors == [row["owner"]], f'{row["tick"]} invalid attack owner')


def side_contacts(lines):
    contacts = defaultdict(list)
    latest = {}
    for line in lines:
        gate = GATE.search(line)
        if gate:
            latest[int(gate[2], 16)] = int(gate[1]), float(gate[4])
        match = HIT.search(line)
        if match and match[1] == "side":
            tick = int(match[5])
            src, dst, selected = (int(match[i], 16) for i in (2, 3, 6))
            when, gap = latest.get(dst, (None, None))
            contacts[tick].append((src, dst, selected, float(match[4]), gap if when == tick else None))
    return contacts


def measure(rows, gates, hits, unlocked, sides):
    counts = Counter()
    late = review_wave(rows, gates, hits, unlocked, counts)
    require(not counts["unlocked_recontacts"], "unchecked follow-through")
    if late:
        print("later same-move damage", late)
    boss = rows[0]["wave"] == 5
    if boss:
        require(not counts["queries"], "secondary check against solo boss")
    for i, row in enumerate(rows):
        single_owner(row)
        t = row["tick"]
        ids = {e["id"] for e in row["enemies"]}
        for src, dst, selected, radius, gap in sides.get(t, ()):
            if src not in ids and dst in ids and selected and selected != dst:
                require(False in gates.get((t, dst), ()), f"{t} unchecked side contact")
                counts["secondary_contacts"] += 1
                # Review flag only. Root distance does not determine collision.
                if radius >= 2600 and i:
                    slot = next(j for j, e in enumerate(row["enemies"]) if e["id"] == dst)
                    old, new = rows[i-1]["enemies"][slot], row["enemies"][slot]
                    if old["gen"] == new["gen"] and new["live"] and old["hp"] > new["hp"]:
                        print("reach", t, row["move"], row["frame"], radius, gap,
                              "HP drop", old["hp"] - new["hp"])
        if i:
            previous = rows[i-1]
            for slot in range(len(row["enemies"])):
                if depth_cancel(previous, row, slot):
                    counts["depth_cancels"] += 1
            for group in impacts(previous, row, hits[t]):
                if boss:
                    counts["boss_hits"] += 1
                if len(group) >= 3:
                    counts["triple_ticks"] += 1
    for tick, sign, distance in depth_steps(rows):
        if distance > 180:
            counts["positive_z" if sign > 0 else "negative_z"] += 1
            print("depth", tick, round(sign * distance, 1))
    return counts


def check(log, trace):
    check_loading(log, True, "very-hard")
    with log.open(errors="replace") as stream:
        gates, hits, retained, unlocked = decisions(stream, 0)
    with log.open(errors="replace") as stream:
        sides = side_contacts(stream)
    with log.open(errors="replace") as stream:
        for line in stream:
            if "[tf-pace]" in line:
                require("level=3 " in line, "difficulty changed")
    verify_route(trace)
    totals = defaultdict(Counter)
    groups = groupby(arena_attempts(stream_rows(trace)),
                     lambda item: (item[1]["arena"], item[0]))
    for (arena, (attempt, wave)), group in groups:
        rows = [r for _, r in group if r["phase"] == 0]
        require(rows, "missing fight")
        counts = measure(rows, gates, hits, unlocked, sides)
        print(arena, attempt, wave, dict(counts))
        totals[arena, "boss" if wave == 5 else "crowd"].update(counts)
    require(sum(c["queries"] for c in totals.values()) == sum(map(len, gates.values())),
            "unmatched overlap queries")
    for arena in (46, 15):
        crowd, boss = totals[arena, "crowd"], totals[arena, "boss"]
        print(arena, "crowd", dict(crowd), "boss", dict(boss))
        require(crowd["positive_z"] and crowd["negative_z"], "missing depth direction")
        require(crowd["multi_ticks"] and crowd["secondary_contacts"] and crowd["skipped"],
                "missing crowd coverage")
        require(boss["positive_z"] and boss["negative_z"], "missing boss depth direction")
        require(boss["boss_hits"], "missing solo boss damage")
    print("PASS strict route", dict(retained))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("trace", type=Path)
    args = parser.parse_args()
    check(args.log, args.trace)
