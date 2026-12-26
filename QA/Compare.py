"""Compare the first Backstreets CPU encounter under continuous Right.

Use a private Expanded binary observation and one or more Classic gameplay
traces. Only timings and damage totals are printed. No game memory is written.
"""

from __future__ import annotations

import argparse
import json
import math
import re
import struct
from dataclasses import dataclass
from pathlib import Path


@dataclass
class Tick:
    separation: float
    life: int
    delay: int | None
    attack: bool
    right: bool


def reference(folder):
    # Each local RAM sample is prefixed by the frame counter. The actor
    # blocks begin at A9228, the CPU slice at 9F200. Addresses below are
    # relative to those slices. Ignore the intro and align on positive HP.
    with (folder / "samples.bin").open("rb") as stream:
        prev = None
        while raw := stream.read(32772):
            if len(raw) != 32772:
                raise ValueError("Incomplete Expanded frame")
            def read(off, fmt="i"):
                return struct.unpack_from("<" + fmt, raw, off + 4)[0]
            actor = 0x188C
            cpu = 0x4A00 + 0x118
            if read(actor + 0x3F4) <= 0:
                if prev is not None:
                    break
                continue
            distance = math.hypot(read(actor + 0xF68) - read(0xF68),
                                  read(actor + 0xF70) - read(0xF70))
            delay = read(cpu + 104, "h")
            # A positive refill and new attack input identify decisions,
            # including the start of a follow-up (SLUS 80058958).
            attack = prev is not None and delay > max(0, prev) and read(cpu + 4, "H") & 0xF0
            prev = delay
            # Holding forward can resolve to a different relative direction
            # after a side switch. Verify the raw D-pad state independently.
            pad_offset = 0x4A00 + 0x900 + 0x300 + 0x400 + 0x1000 + 0x168
            yield Tick(distance, read(0x3F4) >> 16, delay, bool(attack), bool(read(pad_offset,"H") & 0x2000))


def classic(folder):
    previous_tick = None
    first = None
    with (folder / "gameplay.jsonl").open("rb") as stream:
        for line in stream:
            if not line.endswith(b"\n"):
                break
            row = json.loads(line)
            enemy = row["enemies"][0]
            if row["chapter"] or row["boss"]:
                break
            if first is None:
                if not enemy["live"]:
                    continue
                first = enemy["gen"]
            if not enemy["live"] or enemy["gen"] != first:
                break
            if previous_tick is not None and row["tick"] != previous_tick+1:
                raise ValueError(f"Skipped simulation tick after {previous_tick}")
            previous_tick = row["tick"]
            yield Tick(enemy["range"], row["hp"], enemy.get("cpuDelay"),
                       bool(enemy["strike"] or enemy["sent"]), row["axes"][0] > 0)


def report(label, rows):
    def first(predicate):
        return next((i for i, row in enumerate(rows) if predicate(row)), None)
    attacks = [i for i, row in enumerate(rows) if row.attack]
    hits = [(i, rows[i-1].life-row.life) for i, row in enumerate(rows) if i and row.life < rows[i-1].life]
    print(f"{label} | {sum(r.right for r in rows)}/{len(rows)} | "
          f"{first(lambda r: r.separation < 1536)} | "
          f"{first(lambda r: r.delay is not None and r.delay <= 0)} | "
          f"{attacks} | {hits} | {rows[-1].life}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reference", type=Path, help="Expanded folder containing samples.bin")
    parser.add_argument("runs", type=Path, nargs="+", help="Observe replay folders")
    parser.add_argument("--ticks", type=int, default=400, help="maximum aligned sample count")
    args = parser.parse_args()
    samples = [("Expanded", list(reference(args.reference)))]
    for folder in args.runs:
        log = (folder / "game.log").read_text(errors="replace")
        pick = re.search(r"\[tf-select\] fighter=(\d+) stage=1 ", log)
        if not pick:
            raise ValueError(f"Cannot identify first-stage fighter in {folder}")
        samples.append((f"{folder.name} fighter {pick[1]}", list(classic(folder))))
    count = min(args.ticks, *(len(rows) for label, rows in samples))
    if count <= 0:
        raise ValueError("Missing first soldier encounter or invalid sample count")
    print("Offsets start at soldier spawn (tick 0). Check the Right counts and fighter IDs.")
    print("Run | Right | First <1536 | Delay expired | Attacks | Hits (tick, HP lost) | Player HP")
    for label, rows in samples:
        report(label, rows[:count])


if __name__ == "__main__":
    main()
