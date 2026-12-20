"""Review the two arena 15 near misses in M14.13 from private replay pairs.

The recorded stage runs along world X. Recompute from rounded log geometry
and compare with the full precision runtime decision before drawing it.
"""
import argparse
import json
from pathlib import Path

from check_force_alignment import clearance, geometry, records
from check_force_interactions import contacts, same_actor
from check_force_overlap import GATE
from check_force_pair import require


def review(log, trace, tick, expected):
    with log.open(errors="replace") as stream:
        lines = [line for line in records(stream) if str(tick) in line]
    gates = [m for line in lines if (m := GATE.search(line)) and int(m[1]) == tick
             and 0 < float(m[4]) <= 10]
    require(len(gates) == 1, "expected one borderline query")
    gate = gates[0]
    require(float(gate[4]) == expected and gate[5] == "0" and gate[6] == "1",
            "unexpected strict decision")
    dst = int(gate[2], 16)
    shapes = [line.split() for line in lines
              if line.startswith(f"[geometry] {tick} {gate[2]} ")]
    require(len(shapes) == 1 and shapes[0][3] == "native", "unexpected fallback")
    fields = shapes[0]
    _, attack, hurt = geometry(fields)
    gap, i, j = min((clearance([a], [b], (1, 0)), i, j)
                    for i, a in enumerate(attack) for j, b in enumerate(hurt))
    native = clearance(attack, hurt)
    require(abs(gap - expected) < .01 and native > 0, "geometry mismatch")
    window = []
    with trace.open() as stream:
        for line in stream:
            row = json.loads(line)
            if tick-1 <= row["tick"] <= tick+8:
                window.append(row)
            if row["tick"] >= tick+8:
                break
    require([r["tick"] for r in window] == list(range(tick-1, tick+9)), "trace gap")
    row = window[1]
    ids = [e["id"] for e in row["enemies"]]
    slot = ids.index(dst)
    require(row["arena"] == 15 and row["wave"] == 4 and row["target"] >= 0
            and ids[row["target"]] == int(gate[3], 16) and same_actor(window, slot)
            and [row["move"], row["frame"]] == list(map(int, fields[4:6])),
            "wrong trace or actor")
    hp = [r["enemies"][slot]["hp"] for r in window]
    require(len(set(hp)) == 1 and all(d != dst for _, d in contacts(lines)[tick]),
            "review damage to skipped defender")
    print(tick, "gap", expected, "recomputed", round(gap, 3), "3D", round(native, 3),
          "HP", hp[0], "attack", i, "hurt", j, "at tick HP drops",
          [a["hp"]-b["hp"] for a, b in zip(window[0]["enemies"], row["enemies"])])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("kazuya", "feng"):
        parser.add_argument("--" + name, nargs=2, type=Path, required=True)
    args = parser.parse_args()
    review(*args.kazuya, 30474, 2.595)
    review(*args.feng, 22701, 5.602)
