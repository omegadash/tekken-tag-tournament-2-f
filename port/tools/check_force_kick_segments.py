"""Attribute synchronized Jun side contacts without changing the game.

The M14.17 trace records native inputs, not the winning segment. A vertical
miss is invariant under the fallback. XY gate and aligned cylinder distances
are separate reconstructions from rounded gameplay telemetry.
"""
import math

from check_force_alignment import clearance
from check_force_jun_reach import BODY, spheres
from check_force_overlap import GATE
from check_force_pair import require


def gate_gaps(log):
    result = {}
    with log.open(errors="replace") as stream:
        for line in stream:
            m = GATE.search(line)
            if m and m[6] == "0":
                result.setdefault((int(m[1]), int(m[2], 16)), []).append(
                    (int(m[3], 16), float(m[4])))
    return result


def axes(root, enemy):
    """Invert the gameplay trace's along/depth rotation, not the perspective view."""
    x, _, z, u, _, w = root
    dx, dz = u-x, w-z
    radius = math.hypot(dx, dz)
    along, depth = enemy["along"], enemy["depth"]
    length = math.hypot(along, depth)
    require(radius > 1 and abs(length-radius) < .02, "inconsistent floor range")
    require(abs(along) > 1.02, "ambiguous side")
    right = ((dx*along+dz*depth)/(radius*length), (dz*along-dx*depth)/(radius*length))
    return right, math.copysign(radius, along)


def align(point, origin, angle, sign, offset=0):
    # Work directly in arena-right and depth coordinates. Translation and
    # the final common rotation leave cylinder distances unchanged.
    x, y, z = point
    x -= origin[0]
    z -= origin[2]
    s, c = math.sin(angle), math.cos(angle)
    return offset+sign*(x*s+z*c), y, sign*(-x*c+z*s)


def above(segment, hurt):
    """Minimum height above the entire guard. Only positive values prove a miss."""
    return min(segment[1], segment[4]) - max(h[1]+h[3] for h in hurt)


def signed(value):
    # No common vertical interval means no finite horizontal gap.
    return round(value, 2) if math.isfinite(value) else None


def rig_gap(attacker, defender, links):
    guard = list(spheres(defender, BODY))
    return min(math.dist(a, b)-ra-rb for _, _, ra, a in spheres(attacker, links)
               for _, _, rb, b in guard)


def analyze(row, enemy, query, pairs, gate):
    root, attack, hurt = query
    (start, _), (end, guard) = pairs
    require(len(attack) == 2 and len(hurt) == 14, "expected two segments and 14 hurt volumes")
    require(all(h[3] > 0 and h[5] > 0 and abs(h[4]-h[5]**2) < .01 for h in hurt),
            "unexpected cylinder")
    require(math.dist((root[0], root[2]), row["root"]) < .02, "stale attacker root")
    for segment, a, b in zip(attack, (start[19], end[17]), (end[19], end[19])):
        require(max(math.dist(a, segment[:3]), math.dist(b, segment[3:])) <= .01,
                "wrong ankle sweep or hip-to-ankle segment")
    right, offset = axes(root, enemy)
    angle = row["facing"]
    dot = math.sin(angle)*right[0] + math.cos(angle)*right[1]
    require(abs(dot) > .051, "unrecorded facing tie-break")
    sign = math.copysign(1, dot)
    moved = [align(h[:3], root[3:], enemy["facing"], -math.copysign(1, offset), offset)
             + tuple(h[3:]) for h in hurt]

    def gaps(segment):
        rotated = align(segment[:3], root, angle, sign) + align(segment[3:], root, angle, sign)
        return (clearance([segment], hurt), clearance([segment], hurt, right),
                clearance([rotated], moved))

    original = [gaps(seg) for seg in attack]
    require(abs(min(g[1] for g in original)-gate) < .05, "strict gap mismatch")
    require(min(g[0] for g in original) > 0, "expected a native miss")
    require(min(g[2] for g in original) < 0, "could not reproduce side contact")
    # A logged side hit plus disjoint vertical spans proves exclusivity.
    # Never choose a winner by the deepest overlap or the strict minimum.
    height = above(attack[0], hurt)
    only_second = height > .01
    if only_second:
        require(original[1][1] <= .05 and original[1][2] < 0, "unexpected second segment")
    # Offline controls. Check each link independently through BOTH stages.
    links = [gaps(end[a]+end[b]) for a, b in ((17, 18), (18, 19), (17, 17))]
    return dict(onlySecond=only_second, above=signed(height),
                gaps=[[signed(x) for x in g] for g in original+links],
                thigh=signed(rig_gap(end, guard, [(17,18,127)])),
                torso=signed(rig_gap(end, guard, BODY[:3])))
