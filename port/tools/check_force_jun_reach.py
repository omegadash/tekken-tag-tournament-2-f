"""Audit Jun's M14.15 secondary contact and compare separately captured poses.

The original trace stores visible floor positions and cores, not every joint.
Sampled limb positions are estimates. Never substitute a nearby screenshot
or confuse a matched pose with the original rendered frame.
"""
import argparse
from collections import defaultdict
import json
import math
from pathlib import Path

from check_force_alignment import clearance, geometry
from check_force_overlap import GATE, decisions
from check_force_pair import require
from check_force_recovery_reach import HIT


def original(log, trace):
    tick = 32742
    with log.open(errors="replace") as stream:
        gates, _, _, _ = decisions(stream, 0)
    rows = {}
    with trace.open() as stream:
        for line in stream:
            r = json.loads(line)
            if tick-4 <= r["tick"] <= tick+1:
                rows[r["tick"]] = r
    prev, current, shown = (rows[t] for t in (tick-1, tick, tick+1))
    require((current["arena"], current["wave"], current["move"], current["frame"])
            == (15, 3, 102746472, 30), "wrong capture")
    require(prev["target"] == 3 and current["target"] == -1, "expected primary KO")
    dst = current["enemies"][0]["id"]
    primary = current["enemies"][3]["id"]
    with log.open(errors="replace") as stream:
        hits = [m for line in stream if (m := HIT.search(line)) and int(m[5]) == tick]
    require(len(hits) == 2, "missing contact")
    with log.open(errors="replace") as stream:
        gaps = [float(m[4]) for line in stream if (m := GATE.search(line))
                and tick-4 <= int(m[1]) <= tick and int(m[2],16) == dst]
    require(gaps == [486.331, 245.333, .532, .142, -.194], "wrong gap history")
    require(abs(current["enemies"][0]["range"] - 3018.4) < .1, "wrong root range")
    player = int(hits[0][2], 16)
    require({(m[1], int(m[2], 16), int(m[3], 16), int(m[6], 16)) for m in hits}
            == {("side", player, dst, primary), ("native", player, primary, primary)},
            "wrong contact pair")
    require(all(gates[t, dst] == [True] for t in range(tick-4, tick))
            and gates[tick, dst] == [False], "wrong skip sequence")
    require(prev["enemies"][3]["hp"] > 0 and current["enemies"][3]["hp"] == 0,
            "missing primary KO")
    require(prev["enemies"][0]["hp"] - current["enemies"][0]["hp"] == 28,
            "wrong secondary damage")
    require(all(r["enemies"][0]["gen"] == current["enemies"][0]["gen"]
                and r["enemies"][0]["live"] and r["enemies"][0]["id"] == dst
                for r in rows.values()), "secondary changed")
    for t in range(tick-4, tick+1):
        row, pose = rows[t], rows[t+1]
        require(pose["poseTick"] == pose["enemies"][0]["poseTick"] == t, "stale pose")
        print(t, "frame", row["frame"], "root", row["enemies"][0]["range"],
              "pose", round(math.dist(pose["visible"], pose["enemies"][0]["visible"]), 2))
    return current, shown, player


def samples(path, trace, *, allow_partial_tail=False):
    """Join the last model publication per tick to the committed gameplay sample."""
    poses = {}
    queries = defaultdict(list)
    with path.open() as stream:
        for line in stream:
            if allow_partial_tail and not line.endswith("\n"):
                print("Ignoring unfinished final reach record")
                break
            fields = line.split()
            if fields[0] == "pose":
                joints = {int(fields[i]): tuple(map(float, fields[i+1:i+4]))
                          for i in range(5, len(fields), 4)}
                require(all(len(v) == 3 and all(map(math.isfinite, v)) for v in joints.values()),
                        "invalid joint record")
                poses[int(fields[1]), int(fields[2], 16)] = joints
            elif fields[0] == "[geometry]":
                queries[int(fields[1])].append((int(fields[2], 16), geometry(fields)))
    with trace.open() as stream:
        prev = None
        for line in stream:
            r = json.loads(line)
            if prev and r["poseTick"] == prev["tick"] and r["tick"] == prev["tick"]+1:
                yield prev, r, poses, queries.get(prev["tick"], [])
            prev = r


def oriented(core, angle):
    x,z,_,y,_,_,_,hip = core
    s,c = math.sin(angle), math.cos(angle)
    return (x*s+z*c, x*c-z*s, y, hip)


def align(joints, origin, angle, target, facing):
    """Map measured offsets into the original floor pose without scaling."""
    c,s = math.cos(facing-angle), math.sin(facing-angle)
    return {k:(target[0]+(x-origin[0])*c+(z-origin[1])*s, y,
               target[1]+(z-origin[1])*c-(x-origin[0])*s)
            for k,(x,y,z) in joints.items()}

# Subset of the rig and radii in tekken_force_arena.h::GripVolumes.
BODY = [(0,4,208), (4,74,127), (74,74,142), (7,8,88), (8,9,78),
        (11,12,88), (12,13,78), (14,15,127), (15,16,94), (16,20,86),
        (17,18,127), (18,19,94), (19,21,86), (9,81,73), (13,96,73)]
KICK = [(18,19,94), (19,21,86)]


def spheres(joints, links):
    for a,b,r in links:
        for f in (0, 1/3, 2/3, 1):
            yield a, b, r, tuple(x+(y-x)*f for x,y in zip(joints[a], joints[b]))


def swept_gap(pairs, dimensions):
    """Closest approach between the rig spheres under linear interpolation."""
    (leg0, body0), (leg1, body1) = pairs
    best = math.inf
    guard = list(zip(spheres(body0, BODY), spheres(body1, BODY)))
    for (_, _, ra, a), (_, _, _, u) in zip(spheres(leg0, KICK), spheres(leg1, KICK)):
        for (_, _, rb, b), (_, _, _, v) in guard:
            start = [x-y for x,y in zip(a[:dimensions], b)]
            delta = [x-y-s for x,y,s in zip(u, v, start)]
            length2 = sum(d*d for d in delta)
            t = -sum(s*d for s,d in zip(start, delta))/length2 if length2 else 0
            t = max(0, min(1, t))
            best = min(best, math.hypot(*(s+t*d for s,d in zip(start, delta))) - ra - rb)
    return best


def bearing(row):
    x,z = row["root"]
    u,v = row["visible"]
    return math.atan2(u-x, v-z)


def matched(a,r,poses,q,pid):
    t = r["tick"]
    if not (r["frame"] == a["frame"] and r["posture"] == a["posture"]
            and r["shapes"] == a["shapes"] and q and r["poseTick"] == t-1):
        return
    target = a["enemies"][0]
    for dst,(root, attack, hurt) in q:
        i = next(i for i,e in enumerate(r["enemies"]) if e["id"] == dst)
        e = r["enemies"][i]
        if (e["frame"], e["posture"], e["role"], e["poseTick"]) != (
                target["frame"], target["posture"], target["role"], t-1):
            continue
        def error(orig, sample, angle, new):
            return math.dist(oriented(orig, angle), oriented(sample, new))
        player_error = error(a["cores"][0], r["cores"][0], bearing(a), bearing(r))
        guard_error = error(a["cores"][1], r["cores"][i+1], target["facing"], e["facing"])
        if player_error > 10 or guard_error > .1:
            continue
        # Check the actual query against the prior two model publications.
        require(all(math.dist(poses[k,pid][19], point) < .01
                    for k,point in ((t-2,attack[0][:3]), (t-1,attack[0][3:]))),
                "unexpected ankle sweep")
        def move(player, joints):
            if player:
                return align(joints, r["root"], bearing(r), a["root"], bearing(a))
            return align(joints, e["visible"], e["facing"], target["visible"], target["facing"])
        mapped = []
        for seg in attack:
            points = move(True, {0:seg[:3], 1:seg[3:]})
            mapped.append(points[0]+points[1])
        bodies = [move(False, {0:h[:3]})[0]+tuple(h[3:]) for h in hurt]
        gap = clearance(mapped,bodies,(1,0))
        native = clearance(mapped,bodies)
        yield t, player_error, gap, native, [(move(True,poses[k,pid]),move(False,poses[k,dst])) for k in (t-2,t-1)]


def compare(current, shown, trace, reach, player):
    results = []
    for r, _, poses, queries in samples(reach, trace):
        for t, error, gap, native, pairs in matched(current, r, poses, queries, player):
            require(math.dist(pairs[1][0][0][::2], shown["visible"]) < 5,
                    "hip displaced from original contact pose")
            results.append((t, error, gap, native, swept_gap(pairs, 2), swept_gap(pairs, 3), pairs))
    require(len(results) >= 2, "insufficient matching rig samples")
    for t, error, gap, native, xy, xyz, _ in results:
        print(t, "core error %.2f projected query %.2f native %.2f rig XY %.2f XYZ %.2f"
              % (error, gap, native, xy, xyz))
    return results


def direct(log, trace, reach):
    """Control case in the new recording. No pose transfer or fitting."""
    tick = 7023
    with log.open(errors="replace") as stream:
        hits = [m for line in stream if (m := HIT.search(line)) and int(m[5]) == tick
                and m[1] == "side" and m[3] != m[6]]
    require(len(hits) == 1, "expected the M14.16 control contact")
    src, dst = (int(hits[0][i],16) for i in (2,3))
    previous = None
    for row, shown, poses, queries in samples(reach, trace):
        if row["tick"] == tick:
            e = row["enemies"][0]
            require(e["id"] == dst and previous["enemies"][0]["hp"] - e["hp"] == 28
                    and row["frame"] == 27 and row["posture"] == 26, "wrong control hit")
            root, attack, hurt = next(data for actor,data in queries if actor == dst)
            require(abs(math.dist(root[:3], root[3:]) - float(hits[0][4])) < .1,
                    "wrong control geometry")
            pairs = [(poses[k,src], poses[k,dst]) for k in (tick-2,tick-1)]
            require(all(math.dist(pair[0][19], point) < .01
                        for pair,point in zip(pairs, (attack[0][:3], attack[0][3:]))),
                    "control sweep mismatch")
            print("control", tick, "native", round(clearance(attack,hurt),2),
                  "rig XYZ", round(swept_gap(pairs,3),2))
            return
        previous = row
    raise ValueError("missing control tick")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("original_log", type=Path)
    parser.add_argument("original_trace", type=Path)
    parser.add_argument("probe_log", type=Path)
    parser.add_argument("probe_trace", type=Path)
    parser.add_argument("reach", type=Path)
    args = parser.parse_args()
    current, shown, player = original(args.original_log, args.original_trace)
    compare(current, shown, args.probe_trace, args.reach, player)
    direct(args.probe_log, args.probe_trace, args.reach)
