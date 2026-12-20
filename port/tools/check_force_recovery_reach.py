"""Audit Jun's posture 13 recovery and long secondary hits in Force replays.

Use one or more --run LOG TRACE pairs. Keep the original launch log with
its own trace. Command timing comes from a separate input transcript.
Optional [geometry] rows are private diagnostic samples, in millimetres.
"""
import argparse
from collections import defaultdict
from itertools import groupby
import json
import math
from pathlib import Path
import re

from check_force_interactions import same_actor
from check_force_pair import require
from check_force_second_arena import attempts, pressure


HIT = re.compile(r"\[tf-contact\] (native|side) attacker=(\w+) defender=(\w+) "
                 r"angle=[^ ]+ radius=([\d.]+) tick=(\d+) selected=(\w+)")


def read_log(lines):
    hits = defaultdict(list)
    geometry = {}
    for line in lines:
        hit = HIT.search(line)
        if hit:
            path, src, dst, radius, tick, selected = hit.groups()
            hits[int(tick)].append((path, int(src, 16), int(dst, 16),
                                    float(radius), int(selected, 16)))
        elif line.startswith("[geometry] "):
            _, tick, dst, path, move, frame, count, *fields = line.split()
            count = int(count)
            require(1 <= count <= 4 and len(fields) == 6 + count*6 + 84, "bad geometry")
            coords = list(map(float, fields))
            geometry[int(tick), int(dst, 16), path] = coords[:6 + count*6]
    return hits, geometry


def dimensions(points):
    # Attack segments are pairs of XYZ endpoints. Compare horizontal radii,
    # without treating a root or an endpoint as the edge of a collision volume.
    def distance(i):
        return math.hypot(points[i] - points[0], points[i+2] - points[2])
    return distance(3), max(distance(i) for i in range(6, len(points), 3))


def grounded(rows, hits):
    for prone, group in groupby(enumerate(rows), lambda x: x[1]["posture"] == 13):
        if not prone:
            continue
        block = list(group)
        start, first = block[0]
        end = block[-1][0] + 1
        walk = next((i for i in range(end, len(rows))
                     if rows[i]["canWalk"] or rows[i]["posture"] == 13), None)
        require(all(r["wakeProtected"] and r["hp"] == first["hp"] for _, r in block),
                f'{first["tick"]} exposed prone player')
        if walk is None or not rows[walk]["canWalk"]:
            continue
        axis = next((r["tick"] for _, r in block if any(r["axes"])), None)
        kick = None
        for j in range(end, walk):
            r = rows[j]
            e = r["enemies"][1]
            damage = rows[j-1]["enemies"][1]["hp"] - e["hp"]
            if (r["posture"] == 5 and 0 < r["shapes"] <= 4 and damage > 0
                    and same_actor(rows[start:j+1], 1)
                    and any(dst == e["id"] and src not in {v["id"] for v in r["enemies"]}
                            for _, src, dst, _, _ in hits.get(r["tick"], ()))):
                kick = (r["tick"], damage)
                break
        yield dict(start=first["tick"], duration=len(block), axis=axis,
                   exit=rows[end]["tick"], walk=rows[walk]["tick"], kick=kick)


def secondary(rows, hits, geometry):
    for prev, r in zip(rows, rows[1:]):
        t = r["tick"]
        if r["posture"] != 26 or not 0 < r["shapes"] <= 4:
            continue
        ids = [e["id"] for e in r["enemies"]]
        for path, src, dst, radius, selected in hits.get(t, ()):
            if (not src or not selected or selected == dst or src in ids or dst not in ids
                    or radius < 1750 or selected not in ids):
                continue
            i = ids.index(dst)
            if not same_actor([prev, r], i) or not prev["enemies"][ids.index(selected)]["live"]:
                continue
            damage = prev["enemies"][i]["hp"] - r["enemies"][i]["hp"]
            if damage <= 0:
                continue
            result = dict(tick=t, frame=r["frame"], slot=i, path=path, radius=radius,
                          damage=damage)
            original = geometry.get((t, dst, "native"))
            if original:
                distance, reach = dimensions(original)
                require(abs(distance - radius) < 0.2, f"{t} geometry/log mismatch")
                result["endpoint"] = round(reach, 1)
                if path == "side":
                    after = dimensions(geometry[t, dst, "side"])
                    require(abs(distance - after[0]) < 0.2 and abs(reach - after[1]) < 0.2,
                            f"{t} changed separation or endpoint radius")
            yield result


def check(log_path, trace_path):
    with log_path.open(encoding="utf-8", errors="replace") as stream:
        hits, geometry = read_log(stream)
    require(hits, "missing tf-contact diagnostics")
    with trace_path.open(encoding="utf-8") as stream:
        rows = (json.loads(line) for line in stream if line.strip())
        for _, group in groupby(attempts(rows), lambda x: (x[1]["arena"], x[0])):
            fight = [r for _, r in group if r["phase"] == 0]
            if not fight:
                continue
            stats = pressure(fight)
            require(not stats["review"], f'pressure review {stats["review"][:4]}')
            if fight[0]["wave"] == 5:
                yield from grounded(fight, hits)
            else:
                yield from secondary(fight, hits, geometry)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", nargs=2, action="append", type=Path, required=True,
                        metavar=("LOG", "TRACE"))
    args = parser.parse_args()
    for log, trace in args.run:
        events = list(check(log, trace))
        print(trace.parent.name, trace.name, len(events), "samples")
        for event in events:
            print(json.dumps(event))
