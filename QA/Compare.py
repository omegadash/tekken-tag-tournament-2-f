"""Compare the first CPU or a chapter boss, including player travel.

Use a private Expanded binary observation and one or more Classic gameplay
traces. Only timings, displacement and damage totals are printed. No game memory is written.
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
    axis: int
    actor_hp: int
    x: float
    z: float

    @property
    def right(self):
        return self.axis > 0


def reference(folder, chapter=0, boss=False):
    # Each local RAM sample is prefixed by the frame counter. The actor
    # blocks begin at A9228, the CPU slice at 9F200. Addresses below are
    # relative to those slices. Ignore the intro and align on positive HP.
    with (folder / "samples.bin").open("rb") as stream:
        previous_buttons = None
        while raw := stream.read(32772):
            if len(raw) != 32772:
                raise ValueError("Incomplete Expanded frame")
            def read(off, fmt="i"):
                return struct.unpack_from("<" + fmt, raw, off + 4)[0]
            actor = 0x188C
            cpu = 0x4A00 + 0x118
            script = 0x4A00 + 0x900 + 0x300 + 0x400
            # The Doctor is active during the unplayable entrance. His
            # first decision lands on the release tick (counter 151).
            if read(script + 0x6F0) < 151:
                continue
            if read(script - 0x400 + 0xAC) != chapter:
                raise ValueError(f"Wrong reference chapter in {folder}")
            if read(0x18, "h") != 7:
                raise ValueError(f"Expected Xiaoyu in {folder}")
            if read(actor + 0x3F4) <= 0 or (read(script + 0x6D0) == 2) != boss:
                if previous_buttons is not None:
                    break
                continue
            distance = math.hypot(read(actor + 0xF68) - read(0xF68),
                                  read(actor + 0xF70) - read(0xF70))
            delay = read(cpu + 104, "h")
            # A command may leave the timer unchanged, especially in a
            # string. Some gate openers also start before a positive reload.
            # Count edges in the attack mask, including whiffed inputs.
            buttons = read(cpu + 4, "H") & 0xF0
            attack = buttons and previous_buttons != buttons
            previous_buttons = buttons
            # Holding forward can resolve to a different relative direction
            # after a side switch. Verify the raw D-pad state independently.
            pad_offset = 0x4A00 + 0x900 + 0x300 + 0x400 + 0x1000 + 0x168
            pad = read(pad_offset, "H")
            axis = int(bool(pad & 0x2000)) - int(bool(pad & 0x8000))
            yield Tick(distance, read(0x3F4) >> 16, delay, bool(attack), axis,
                       read(actor + 0x3F4) >> 16, read(0xF68), read(0xF70))


def classic(folder, chapter=0, boss=False):
    previous_tick = None
    first = None
    with (folder / "gameplay.jsonl").open("rb") as stream:
        for line in stream:
            if not line.endswith(b"\n"):
                break
            row = json.loads(line)
            if row["chapter"] != chapter or bool(row["boss"]) != boss:
                if first is not None:
                    break
                continue
            enemy = row["enemies"][int(boss)]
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
                       bool(enemy["strike"] or enemy["sent"]), row["axes"][0], enemy["hp"],
                       row["along"], row["depth"])


def report(label, rows):
    def first(predicate):
        return next((i for i, row in enumerate(rows) if predicate(row)), None)
    attacks = [i for i, row in enumerate(rows) if row.attack]
    hits = [(i, rows[i-1].life-row.life) for i, row in enumerate(rows) if i and row.life < rows[i-1].life]
    print(f"{label} | {rows[0].separation:.0f} | {sum(r.right for r in rows)}/{len(rows)} | "
          f"{first(lambda r: r.separation < 1536)} | "
          f"{first(lambda r: r.delay is not None and r.delay <= 0)} | "
          f"{attacks} | {hits} | {rows[-1].life}")


def travel(samples, count):
    # Compare displacement, so a two-unit difference in the initial floor
    # origin cannot be mistaken for movement. Stop on contact or release.
    axis = samples[0][1][0].axis
    if not axis:
        raise ValueError("Expected Left or Right on the first reference tick")
    for i in range(count):
        if any(rows[i].axis != axis or rows[i].life != rows[0].life for _, rows in samples):
            count = i
            break
    if count < 2:
        raise ValueError("No shared movement interval")
    print(f"Continuous {'Right' if axis > 0 else 'Left'} before first HP loss")
    print("Run | Tick | Along | Depth | Distance from Expanded")
    for i in sorted({10, 20, 35, 75, count-1}):
        if i >= count:
            continue
        ref = samples[0][1]
        dx, dz = ref[i].x-ref[0].x, ref[i].z-ref[0].z
        for label, rows in samples:
            x, z = rows[i].x-rows[0].x, rows[i].z-rows[0].z
            print(f"{label} | {i} | {x:.1f} | {z:.1f} | {math.hypot(x-dx,z-dz):.1f}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reference", type=Path, help="Expanded folder containing samples.bin")
    parser.add_argument("runs", type=Path, nargs="+", help="Observe replay folders")
    parser.add_argument("--ticks", type=int, default=400, help="maximum aligned sample count")
    parser.add_argument("--chapter", type=int, choices=range(5), default=0)
    parser.add_argument("--gate-boss", action="store_true", help="use the chapter's final duel")
    parser.add_argument("--travel", action="store_true", help="compare uninterrupted horizontal movement")
    args = parser.parse_args()
    boss = args.gate_boss or args.chapter == 4
    samples = [("Expanded", list(reference(args.reference, args.chapter, boss)))]
    for folder in args.runs:
        log = (folder / "game.log").read_text(errors="replace")
        pick = re.search(rf"\[tf-select\] fighter=(\d+) stage={args.chapter+1} ", log)
        if not pick or pick[1] != "7":
            raise ValueError(f"Expected Xiaoyu in chapter {args.chapter} in {folder}")
        samples.append((folder.name, list(classic(folder, args.chapter, boss))))
    count = min(args.ticks, *(len(rows) for label, rows in samples))
    if count <= 0:
        raise ValueError("Missing first soldier encounter or invalid sample count")
    if len({rows[0].actor_hp for _, rows in samples}) != 1:
        raise ValueError("Opening enemy health differs")
    if args.travel:
        travel(samples, count)
        return
    print(f"Chapter {args.chapter}, {'boss' if boss else 'soldier'}, {samples[0][1][0].actor_hp} HP. "
          "Tick 0 is the first playable frame with this opponent. "
          "Range and commands follow the lead opponent. HP includes all sources.")
    print("Run | Start range | Right | First <1536 | Delay expired | Attack inputs | Hits (tick, HP lost) | Player HP")
    for label, rows in samples:
        report(label, rows[:count])


if __name__ == "__main__":
    main()
