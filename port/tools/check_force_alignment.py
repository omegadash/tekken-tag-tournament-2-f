"""Measure secondary collision alignment in M14.9 diagnostic captures.

Compare the original attack and hurt volumes at the same game tick, before
and after the side-view fallback. The camera-plane check ignores depth and
perspective. It is a geometric screen, not a pixel or mesh overlap test.
"""
import argparse
from collections import Counter
import json
import math
import re
from pathlib import Path

from check_force_interactions import same_actor
from check_force_pair import require
from check_force_recovery_reach import HIT


def clearance(segments, bodies, axis=None):
    """Minimum signed horizontal gap after clipping to each body's height."""
    best = math.inf
    for x, y, z, u, v, w in segments:
        for cx, cy, cz, height, _, radius in bodies:
            if height <= 0 or radius <= 0:
                continue
            lo, hi = 0.0, 1.0
            if v == y:
                if abs(cy-y) > height:
                    continue
            else:
                a, b = sorted(((cy-height-y)/(v-y), (cy+height-y)/(v-y)))
                lo, hi = max(lo, a), min(hi, b)
                if lo > hi:
                    continue
            dx, dz = u-x, w-z
            px, pz = x-cx, z-cz
            if axis is not None:
                px, pz = px*axis[0] + pz*axis[1], 0
                dx, dz = dx*axis[0] + dz*axis[1], 0
            length2 = dx*dx + dz*dz
            t = max(lo, min(hi, -(dx*px + dz*pz)/length2)) if length2 else lo
            best = min(best, math.hypot(px+t*dx, pz+t*dz) - radius)
    return best


def geometry(fields):
    count = int(fields[6])
    data = list(map(float, fields[7:]))
    require(1 <= count <= 4 and len(data) == 6*(15+count)
            and all(map(math.isfinite, data)), "invalid geometry")
    records = [data[i:i+6] for i in range(0, len(data), 6)]
    return records[0], records[1:-14], records[-14:]


def compare(raw, aligned, radius):
    roots, attack, hurt = raw
    new, rotated, moved = aligned
    dx, dz = new[3]-new[0], new[5]-new[2]
    length = math.hypot(dx, dz)
    require(length > 0 and abs(length-radius) < 0.2 and
            abs(math.hypot(roots[3]-roots[0], roots[5]-roots[2])-radius) < 0.2,
            "mismatched pair separation")
    # Aligned roots lie on the camera right axis. Its sign is immaterial.
    return dict(original=clearance(attack, hurt),
                projected=clearance(attack, hurt, (dx/length, dz/length)),
                attack_only=clearance(rotated, hurt),
                defender_only=clearance(attack, moved),
                aligned=clearance(rotated, moved))


def records(lines):
    """Rejoin geometry split between numbers by known asynchronous loggers."""
    stream = iter(lines)
    for line in stream:
        if line.startswith("[geometry] ") and "[" in line[1:]:
            pos = line.index("[", 1)
            prefix, suffix = line[:pos], line[pos:]
            while suffix.startswith("["):
                require(re.fullmatch(r"\[input\] buttons [0-9A-Fa-f]+ visible at [\d.]+ ms"
                                     r"|\[longwait\] NtWait obj=\w+ lr=\w+ bt:(?: [\dA-Fa-f]+)+",
                                     suffix.rstrip()), "unexpected geometry interruption")
                suffix = next(stream, "")
            require(suffix.startswith(" "), "unexpected geometry interruption")
            line = prefix + suffix
        yield line


def contacts(lines):
    pending = {}
    tick = None
    for line in records(lines):
        if line.startswith("[geometry] "):
            fields = line.split()
            current, dst, path = int(fields[1]), int(fields[2], 16), fields[3]
            if current != tick:
                pending.clear()
                tick = current
            if path == "native":
                pending[dst] = {}
            require(dst in pending and path in ("native", "side"), "unpaired geometry")
            pending[dst][path] = geometry(fields)
        match = HIT.search(line)
        if not match:
            continue
        path, src, dst, radius, t, selected = match.groups()
        dst, selected = int(dst, 16), int(selected, 16)
        if not selected or dst == selected or int(t) != tick or dst not in pending:
            continue
        pair = pending.pop(dst)
        detail = {}
        if path == "side":
            require("side" in pair, "missing fallback geometry")
            detail = compare(pair["native"], pair["side"], float(radius))
            require(detail["original"] >= -0.2 and detail["aligned"] <= 0.2,
                    f"{t} fallback disagrees with recorded geometry")
        else:
            _, attack, bodies = pair["native"]
            detail["original"] = clearance(attack, bodies)
            require(detail["original"] <= 0.2, f"{t} native hit has a gap")
        yield int(t), int(src, 16), dst, selected, path, float(radius), detail


def audit(log, trace):
    with log.open(encoding="utf-8", errors="replace") as stream:
        samples = list(contacts(stream))
    require(samples, "no secondary contacts with diagnostic geometry")
    index = 0
    previous = None
    with trace.open(encoding="utf-8") as stream:
        for line in stream:
            if not line.strip():
                continue
            row = json.loads(line)
            while index < len(samples) and samples[index][0] == row["tick"]:
                tick, src, dst, selected, path, radius, detail = samples[index]
                index += 1
                require(previous and previous["tick"] == tick-1, "missing preceding tick")
                ids = [e["id"] for e in row["enemies"]]
                require(src not in ids and dst in ids and selected in ids, "wrong roster")
                slot = ids.index(dst)
                damage = previous["enemies"][slot]["hp"] - row["enemies"][slot]["hp"]
                if (damage <= 0 or not previous["enemies"][ids.index(selected)]["live"]
                        or not same_actor([previous, row], slot)):
                    continue
                yield dict(tick=tick, slot=slot, path=path, radius=radius, damage=damage,
                           **detail)
            previous = row
    require(index == len(samples), "unmatched log and trace ticks")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("trace", type=Path)
    args = parser.parse_args()
    counts = Counter()
    for event in audit(args.log, args.trace):
        counts[event["path"]] += 1
        if event["path"] == "side" and event["projected"] > 0:
            counts["positive_gap"] += 1
        print(json.dumps({k: ("no height overlap" if math.isinf(v) else round(v, 2))
                          if isinstance(v, float) else v for k, v in event.items()}))
    require(counts, "no damaging secondary contacts")
    print(dict(counts))
