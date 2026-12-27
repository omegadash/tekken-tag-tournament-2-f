"""Compare the opening encounter or a chapter boss, including player travel.

Use a private Expanded binary observation and one or more Classic gameplay
traces. Optional pressure details include CPU commands and animation timings.
Use --sustained for both soldiers over the longest shared interval through
the first player KO. Add --spacing for floor positions throughout play
or --ticks to compare a shorter opening window. Use --gate-summary --ticks 500
for the first command, contact and player health timeline in a gate duel.
No game memory is written.
"""

from __future__ import annotations

import argparse
import json
import math
import re
import struct
from dataclasses import astuple, dataclass
from pathlib import Path
from statistics import median


@dataclass
class Fighter:
    command: int
    move: int
    frame: int
    active: bool
    action: int
    separation: float | None = None
    # Relative to the player in Expanded floor coordinates. A missing
    # position denotes an absent actor. The CPU attack flag is independent.
    position: tuple[float, float] | None = None
    # HP after an observed loss. Zero marks a KO.
    hp_after_loss: int | None = None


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
    fighters: tuple[Fighter, ...] = ()
    contacts: tuple[tuple[int, str, int], ...] = ()
    first_contact_power: int | None = None

    @property
    def right(self):
        return self.axis > 0


def reference(folder, chapter=0, boss=False, pressure=False):
    # Each local RAM sample is prefixed by the frame counter. The actor
    # blocks begin at A9228, the CPU slice at 9F200. Addresses below are
    # relative to those slices. Ignore the intro and align on positive HP.
    with (folder / "samples.bin").open("rb") as stream:
        previous_buttons = None
        previous_hp = [0, 0]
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
            # A partner can KO the lead and hit P1 on the same tick.
            # Retain that last contact, never the following death pose.
            ending = read(actor + 0x3F4) <= 0
            if (ending and not (pressure and previous_hp[0])) or (read(script + 0x6D0) == 2) != boss:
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
            attack = buttons & ~(previous_buttons or 0)
            previous_buttons = buttons
            # Holding forward can resolve to a different relative direction
            # after a side switch. Verify the raw D-pad state independently.
            pad_offset = 0x4A00 + 0x900 + 0x300 + 0x400 + 0x1000 + 0x168
            pad = read(pad_offset, "H")
            axis = int(bool(pad & 0x2000)) - int(bool(pad & 0x8000))
            tick = Tick(distance, read(0x3F4) >> 16, delay, bool(attack), axis,
                        read(actor + 0x3F4) >> 16, read(0xF68), read(0xF70))
            if pressure:
                fighters = []
                for i in range(1 if boss else 2):
                    c, a = cpu + i * 0x330, actor * (i + 1)
                    life = read(a + 0x3F4)
                    live = life > 0
                    action = read(a + 160, "h")
                    offset = (read(a + 0xF68) - tick.x, read(a + 0xF70) - tick.z)
                    # HP also changes when a slot is cleared or reused.
                    # Require a damage record on the victim this tick.
                    loss = (life < previous_hp[i] and read(a + 0xCE, "B") and
                            any(read(a+j+33, "B") and read(a+j+30, "h") > 0 for j in (0x13C, 0x168)))
                    previous_hp[i] = max(0, life)
                    fighters.append(Fighter(read(c + 4, "H") if live else 0, action,
                                            read(a + 88, "h"), live and bool(read(c + 80, "h")),
                                            action, math.hypot(*offset) if live else None,
                                            offset if live else None, max(0, life >> 16) if loss else None))
                tick.fighters = tuple(fighters)
                if read(0xCE, "B"):
                    records = [j for j in (0x13C, 0x168) if read(j + 33, "B")]
                    if records:
                        tick.first_contact_power = read(records[0] + 28, "h")
                    tick.contacts = tuple(
                        (read(j + 32, "B"), "guard" if read(j + 34, "B") else "hit", read(j + 30, "h"))
                        for j in records)
            if ending and tick.fighters[0].hp_after_loss != 0:
                break
            yield tick
            if ending:
                break


def logged_contacts(log, *, include_power=False):
    contacts = {}
    for line in log.splitlines():
        if "[classic-hit]" not in line or "fromPlayer=0" not in line:
            continue
        fields = dict(re.findall(r"(\w+)=(\S+)", line))
        kind = "guard" if int(fields["flags"], 16) & 0x10000000 else "hit"
        event = (int(fields.get("action", 0)), kind, int(fields["classic"]))
        if include_power:
            event += (int(fields["raw"]) if "raw" in fields else None,)
        contacts.setdefault(int(fields["tick"]), []).append(event)
    return contacts


def classic(folder, chapter=0, boss=False, contacts=None):
    previous_tick = None
    previous_enemies = None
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
            ending = not enemy["live"]
            if enemy["gen"] != first or (ending and contacts is None):
                break
            if previous_tick is not None and row["tick"] != previous_tick+1:
                raise ValueError(f"Skipped simulation tick after {previous_tick}")
            previous_tick = row["tick"]
            tick = Tick(enemy["range"], row["hp"], enemy.get("cpuDelay"),
                        bool(enemy["strike"] or enemy["sent"]), row["axes"][0], enemy["hp"],
                        row["along"], row["depth"])
            if contacts is not None:
                fighters = []
                for slot in ((1,) if boss else (0, 3)):
                    e = row["enemies"][slot]
                    # The native command stays latched through recovery.
                    sent = e["live"] and (e["strike"] or e["sent"])
                    # TraceGameplay writes enemy offsets relative to P1.
                    # Its FloorDepth axis is reversed from Expanded +F70.
                    position = ((e["along"], -e["depth"]) if e["live"] and
                                "along" in e and "depth" in e else None)
                    prior = previous_enemies[slot] if previous_enemies else None
                    loss = (prior and prior["live"] and e.get("onStage") and e.get("id")
                            and prior.get("id") == e["id"] and "gen" in e and prior.get("gen") == e["gen"]
                            and e["hp"] < prior["hp"])
                    fighters.append(Fighter(e["command"] if sent else 0, e["move"], e["frame"],
                                            bool(e["live"]), e.get("classicAttack", 0),
                                            e.get("range") if e["live"] else None, position,
                                            e["hp"] if loss else None))
                previous_enemies = row["enemies"]
                tick.fighters = tuple(fighters)
                events = []
                for action, kind, damage, *power in contacts.get(row["tick"], ()):
                    if not events and power:
                        tick.first_contact_power = power[0]
                    candidates = [i for i, f in enumerate(fighters, 1)
                                  if f.active and action and f.action == action]
                    # Old traces log the action but omit the attacker's slot.
                    source = 1 if boss else candidates[0] if len(candidates) == 1 else 0
                    events.append((source, kind, damage))
                tick.contacts = tuple(events)
            if ending and tick.fighters[0].hp_after_loss != 0:
                break
            yield tick
            if ending:
                break


def hp_losses(rows):
    return [(i, rows[i-1].life-row.life) for i, row in enumerate(rows) if i and row.life < rows[i-1].life]


def report(label, rows):
    def first(predicate):
        return next((i for i, row in enumerate(rows) if predicate(row)), None)
    attacks = [i for i, row in enumerate(rows) if row.attack]
    hits = hp_losses(rows)
    print(f"{label} | {rows[0].separation:.0f} | {sum(r.right for r in rows)}/{len(rows)} | "
          f"{first(lambda r: r.separation < 1536)} | "
          f"{first(lambda r: r.delay is not None and r.delay <= 0)} | "
          f"{attacks} | {hits} | {rows[-1].life}")


def input_edges(seq, expanded):
    # A directional change or a partial button release isn't a second attack.
    mask = 0xF0 if expanded else 0xF000
    return [t for t, fighter in enumerate(seq)
            if fighter.command & mask & ~(seq[t-1].command if t else 0)]


def gate_summary(samples, count):
    """Keep recorded power, resolved damage and actual player HP changes distinct."""
    print(f"Gate duel over {count} shared ticks (0 to {count-1}). A dash means unobserved. "
          "Power precedes damage scaling. Contacts include guards.")
    print("Run | First command | First contact | Kind | Power | Damage | HP losses (tick, amount) | Final HP")
    for i, (label, ticks) in enumerate(samples):
        rows = ticks[:count]
        commands = input_edges([row.fighters[0] for row in rows], i == 0)
        first = next((t for t, row in enumerate(rows) if row.contacts), None)
        kind = power = damage = None
        if first is not None:
            _, kind, damage = rows[first].contacts[0]
            power = rows[first].first_contact_power
        cells = (label, commands[0] if commands else None, first, kind, power, damage,
                 hp_losses(rows), rows[-1].life)
        print(" | ".join("-" if value is None else str(value) for value in cells))


def pressure(label, rows, expanded):
    print(f"{label} ({'Expanded pad' if expanded else 'native input'})")
    print("CPU | Input tick | Mask | Action | Clip start | Clip exit | Since prior start | Since prior exit")
    events = []
    for slot in range(len(rows[0].fighters)):
        seq = [row.fighters[slot] for row in rows]
        edges = input_edges(seq, expanded)

        def transition(t):
            return seq[t].move != seq[t-1].move or seq[t].frame < seq[t-1].frame

        previous_start = previous_end = None
        for t, limit in zip(edges, edges[1:] + [len(seq)]):
            # A dash may buffer a command for eight frames. On CPU 2 the
            # attack flag can rise one frame after the clip starts.
            start = next((s for s in range(t+1, min(limit+1, t+13, len(seq)))
                          if transition(s) and seq[s].frame <= 2
                          and (seq[s].active or slot == 1 and s+1 < len(seq) and seq[s+1].active)), None)
            action = seq[t].action if not expanded else None
            end = interval = gap = None
            if start is not None:
                clip = start
                # A crouching jab resolves from 295 to 353 on frame two.
                if (expanded and seq[start].action == 295 and start+1 < len(seq)
                        and seq[start+1].action == 353 and seq[start+1].frame == 2):
                    clip += 1
                if expanded:
                    action = seq[clip].action
                end = next((s for s in range(clip+1, len(seq)) if transition(s)), None)
                if previous_start is not None:
                    interval = start - previous_start
                if previous_end is not None:
                    gap = start - previous_end
                previous_start, previous_end = start, end
            events.append((t, (slot+1, t, f"0x{seq[t].command:04X}", action, start, end, interval, gap)))
    for _, event in sorted(events):
        print(" | ".join("-" if v is None else str(v) for v in event))
    hits = []
    for i, row in enumerate(rows):
        for source, kind, damage in row.contacts:
            hits.append(f"{i} CPU{source or '?'} {kind} {damage}")
        if i and not row.contacts and row.life < rows[i-1].life:
            hits.append(f"{i} CPU? HP loss {rows[i-1].life-row.life}")
    print("Contacts (tick, CPU, result, damage) | " + (", ".join(hits) or "none"))


@dataclass
class Activity:
    commands: int
    first: int | None
    interval: float | None
    quiet: int
    handoffs: int
    handoff_interval: float | None
    distance: float | None
    hits: int
    guards: int
    damage: int


def activities(rows, expanded):
    """Summarize slot activity and the combined attack stream.

    A handoff means the next input came from a different CPU. It says
    nothing about the internal turn owner. Simultaneous inputs don't
    establish an ordering. No contact can mean a miss, an interruption
    or a truncated observation, so there is no inferred whiff count.
    """
    by_slot = {}
    senders = {}
    for cpu in range(1, len(rows[0].fighters)+1):
        times = input_edges([r.fighters[cpu-1] for r in rows], expanded)
        by_slot[cpu] = times
        for t in times:
            senders.setdefault(t, []).append(cpu)

    incoming = {cpu: [] for cpu in by_slot}
    previous, last = None, 0
    for t in sorted(senders):
        cpu = senders[t][0] if len(senders[t]) == 1 else None
        if previous and cpu and cpu != previous:
            incoming[cpu].append(t - last)
        previous, last = cpu, t

    contacts = [(cpu, kind, damage) for row in rows for cpu, kind, damage in row.contacts]
    result = {}
    for cpu, times in [*by_slot.items(), (None, sorted(senders))]:
        intervals = [b-a for a, b in zip(times, times[1:])]
        # Include the opening wait and trailing silence, even if no
        # buttons were pressed by this soldier in the entire sample.
        quiet = max(b-a-1 for a, b in zip([-1]+times, times+[len(rows)]))
        swaps = incoming[cpu] if cpu else [d for values in incoming.values() for d in values]
        distances = [rows[t].fighters[s-1].separation for t in times
                     for s in senders[t] if cpu is None or s == cpu]
        distances = [d for d in distances if d is not None]
        events = [event for event in contacts if cpu is None or event[0] == cpu]
        result[cpu] = Activity(
            len(times) if cpu else sum(map(len, by_slot.values())),
            times[0] if times else None, median(intervals) if intervals else None,
            quiet, len(swaps), median(swaps) if swaps else None,
            median(distances) if distances else None,
            sum(kind == "hit" for _, kind, _ in events),
            sum(kind == "guard" for _, kind, _ in events),
            sum(damage for _, _, damage in events))
    return result


def sustained(samples, count):
    print(f"Sustained pressure over {count} shared ticks. CPU 1 leads. "
          "Commands count attack button edges, including unconfirmed starts.")
    print("Intervals are median ticks between input ticks. Quiet is the longest stretch with no new "
          "command, including both ends and time before spawn. Handoffs count incoming CPU changes.")
    print("Range is median separation at input. Damage includes recorded chip and overkill. "
          "Unassigned contacts count only in All. A dash means unobserved.")
    print("CPU | Commands | First | Interval | Quiet | Handoffs | Handoff interval | Range | Hits | Guards | Damage")
    reference_rows = samples[0][1][:count]
    for i, (label, ticks) in enumerate(samples):
        rows = ticks[:count]
        mismatch = sum(a.axis != b.axis for a, b in zip(reference_rows, rows))
        unknown = sum(not 1 <= cpu <= len(row.fighters) for row in rows for cpu, _, _ in row.contacts)
        missing = sum(not b.contacts and b.life < a.life for a, b in zip(rows, rows[1:]))
        print(f"{label} | HP {rows[0].life} to {rows[-1].life} | Horizontal input mismatches {mismatch} | "
              f"Unassigned contacts {unknown} | HP drops without contacts {missing}")
        for cpu, stats in activities(rows, i == 0).items():
            cells = ("-" if value is None else f"{value:.1f}".removesuffix(".0") for value in astuple(stats))
            print(f"{cpu or 'All'} | " + " | ".join(cells))


def spacing(samples, count):
    """Use identical live ticks for each slot across runs, including idle frames."""
    live = [t for t in range(count) if all(rows[t].life > 0 for _, rows in samples)]
    slots = len(samples[0][1][0].fighters)
    shared = []
    print("Floor gaps use actor roots in simulation units. Positions require the player and "
          "indicated CPUs alive in every run. Offscreen approaches count. HP drops include "
          "KOs anywhere in the shared window, independent of other runs' slot occupancy.")
    print("Run | CPU | Ticks | Median range | Median along gap | Median depth gap | "
          "Ticks <900 | Ticks <1536 | HP drops | KOs")
    for slot in range(slots):
        times = [t for t in live if all(rows[t].fighters[slot].separation is not None
                                       for _, rows in samples)]
        shared.append(times)
        for label, rows in samples:
            hp = [row.fighters[slot].hp_after_loss for row in rows[:count]]
            losses = f"{sum(v is not None for v in hp)} | {hp.count(0)}"
            if not times:
                print(f"{label} | {slot+1} | 0 | - | - | - | - | - | {losses}")
                continue
            actors = [rows[t].fighters[slot] for t in times]
            if any(f.position is None for f in actors):
                raise ValueError(f"Missing floor offsets in {label} for CPU {slot+1}")
            gaps = [f.separation for f in actors]
            along, depth = zip(*(f.position for f in actors))
            print(f"{label} | {slot+1} | {len(times)} | {median(gaps):.0f} | "
                  f"{median(map(abs, along)):.0f} | {median(map(abs, depth)):.0f} | "
                  f"{sum(d < 900 for d in gaps)} | {sum(d < 1536 for d in gaps)} | {losses}")
    if slots != 2:
        return
    both = set(shared[0]).intersection(shared[1])
    if both:
        print("Run | Pair ticks | Median soldier gap | Opposite sides along stage | Both <1536")
        for label, rows in samples:
            pairs = [rows[t].fighters for t in both]
            gap = median(math.dist(a.position, b.position) for a, b in pairs)
            opposite = sum(a.position[0] * b.position[0] < 0 for a, b in pairs)
            close = sum(max(a.separation, b.separation) < 1536 for a, b in pairs)
            print(f"{label} | {len(both)} | {gap:.0f} | {opposite} | {close}")


def aligned_count(samples, limit=None, through_ko=False):
    count = min(len(rows) for _, rows in samples)
    if limit is not None:
        count = min(count, limit)
    elif not through_ko:
        count = min(count, 400)
    if count <= 0:
        raise ValueError("Missing first soldier encounter or invalid sample count")
    if through_ko:
        for _, rows in samples:
            # Include the final contact, excluding all defeat animations.
            count = next((t+1 for t, row in enumerate(rows[:count]) if row.life <= 0), count)
    return count


REACTION_AGES = (1, 8, 15, 25, 32, 38)


def reaction_distances(rows, start):
    """Player displacement from the contact tick, including any voluntary steps."""
    origin = rows[start]
    result = [None] * len(REACTION_AGES)
    if len(origin.contacts) != 1 or origin.life <= 0:
        return result
    for age, row in enumerate(rows[start + 1:start + REACTION_AGES[-1] + 1], 1):
        if row.contacts or row.life != origin.life:
            break
        if age in REACTION_AGES:
            result[REACTION_AGES.index(age)] = round(math.hypot(row.x - origin.x, row.z - origin.z))
    return result


def reactions(samples, count):
    print("Player travel from contact in floor units, including voluntary movement. "
          "Stop at the next contact, HP change or sample end. ? means uncertain source.")
    print("Run | Tick | CPU | Action | Kind | Damage | " + " | ".join(f"+{age}" for age in REACTION_AGES))
    for label, series in samples:
        rows = series[:count]
        for i, row in enumerate(rows):
            for slot, kind, damage in row.contacts:
                actor = row.fighters[slot-1] if 1 <= slot <= len(row.fighters) else None
                action = actor.action if actor and actor.action else "?"
                values = [str(d) if d is not None else "-" for d in reaction_distances(rows, i)]
                print(label, i, slot if actor else "?", action, kind, damage, *values, sep=" | ")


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
    parser.add_argument("--ticks", type=int, help="maximum aligned ticks (default 400 or all with --sustained)")
    parser.add_argument("--chapter", type=int, choices=range(5), default=0)
    parser.add_argument("--gate-boss", "--boss", action="store_true", help="use the chapter's final duel")
    parser.add_argument("--gate-summary", action="store_true",
                        help="report the first command, contact and HP timeline (implies --gate-boss)")
    parser.add_argument("--reactions", action="store_true", help="report player travel after each contact")
    parser.add_argument("--travel", action="store_true", help="compare uninterrupted horizontal movement")
    parser.add_argument("--pressure", action="store_true", help="compare both CPU commands, clip timing and contacts")
    parser.add_argument("--sustained", action="store_true", help="summarize both CPU slots through the first KO")
    parser.add_argument("--spacing", action="store_true", help="include matched floor gaps and pair positions (implies --sustained)")
    args = parser.parse_args()
    boss = args.gate_boss or args.gate_summary or args.chapter == 4
    args.sustained = args.sustained or args.spacing
    details = args.pressure or args.sustained or args.gate_summary or args.reactions
    samples = [("Expanded", list(reference(args.reference, args.chapter, boss, details)))]
    for folder in args.runs:
        log = (folder / "game.log").read_text(errors="replace")
        pick = re.search(rf"\[tf-select\] fighter=(\d+) stage={args.chapter+1} ", log)
        if not pick or pick[1] != "7":
            raise ValueError(f"Expected Xiaoyu in chapter {args.chapter} in {folder}")
        contacts = logged_contacts(log, include_power=args.gate_summary) if details else None
        samples.append((folder.name, list(classic(folder, args.chapter, boss, contacts))))
    count = aligned_count(samples, args.ticks, args.sustained)
    if len({rows[0].actor_hp for _, rows in samples}) != 1:
        raise ValueError("Opening enemy health differs")
    if args.travel:
        travel(samples, count)
        if not details:
            return
    if args.reactions:
        reactions(samples, count)
        if not (args.gate_summary or args.pressure or args.sustained):
            return
    if args.gate_summary:
        print(f"Chapter {args.chapter}, boss, {samples[0][1][0].actor_hp} HP.")
        gate_summary(samples, count)
        if not (args.pressure or args.sustained):
            return
    if args.sustained:
        print(f"Chapter {args.chapter}, {'boss' if boss else 'soldier'}, {samples[0][1][0].actor_hp} HP.")
        sustained(samples, count)
        if args.spacing:
            spacing(samples, count)
        if not args.pressure:
            return
    print(f"Chapter {args.chapter}, {'boss' if boss else 'soldier'}, {samples[0][1][0].actor_hp} HP. "
          "Tick 0 is the first playable frame with this opponent. "
          "Range and commands follow the lead opponent. HP includes all sources.")
    print("Run | Start range | Right | First <1536 | Delay expired | Attack inputs | Hits (tick, HP lost) | Player HP")
    for label, rows in samples:
        report(label, rows[:count])
    if args.pressure:
        print("Clip exit is the first changed move or frame restart. Gaps are per CPU. "
              "A dash means unobserved. CPU? indicates uncertain attribution.")
        for i, (label, rows) in enumerate(samples):
            pressure(label, rows[:count], i == 0)


if __name__ == "__main__":
    main()
