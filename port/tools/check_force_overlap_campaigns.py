"""Compare matched Very Hard Jun campaigns with the M14.11 diagnostic build.

Report every attempt. A button press alone does not count as a target change
or a completed throw. Geometry logs must stay paired with their own traces.
"""
import argparse
from collections import Counter, defaultdict
from itertools import groupby
import json
from pathlib import Path

from check_force_alignment import audit
from check_force_interactions import evidence, impacts, same_actor
from check_force_loading import check as check_loading
from check_force_overlap import GATE, MODES, decisions, review_wave
from check_force_pair import require
from check_force_second_arena import attempts, check_arena


def target_events(rows):
    """Follow a requested cycle through a deferred pin, excluding automatic KOs."""
    pending = None
    released = False
    for j, row in enumerate(rows):
        slot = row["target"]
        if row["rb"] == 3:
            pending = None
            released = bool(j and rows[j-1]["target"] >= 0 and slot < 0 and row["free"])
            if released:
                yield "release", row["tick"]
        elif row["rb"] == 2:
            pending = None
            if released and slot >= 0 and not row["free"] and row["pin"]:
                yield "relock", row["tick"]
            released = False
        elif row["rb"] == 1 and j:
            old = rows[j-1]["target"]
            pending = (j-1, old) if old >= 0 else None
            released = False
        if pending is None:
            continue
        start, old = pending
        if not same_actor([rows[start], row], old) or row["free"]:
            pending = None
        elif not row["pending"]:
            if slot >= 0 and slot != old and row["pin"]:
                target = row["enemies"][slot]
                if target["live"] and target["gen"]:
                    yield ("entry_cycle" if target["entry"] else "cycle"), row["tick"]
            pending = None


def stream_rows(trace):
    with trace.open(encoding="utf-8") as stream:
        for line in stream:
            if line.strip():
                yield json.loads(line)


def arena_attempts(rows):
    """Retry counts restart at one when Tulip gives way to arena 15."""
    for _, group in groupby(rows, lambda r: r["arena"]):
        yield from attempts(group)


def verify_route(trace):
    groups = groupby(stream_rows(trace), lambda r: r["arena"])
    life = 180
    for arena in (46, 15):
        actual, rows = next(groups, (None, None))
        require(actual == arena, "incomplete route")
        final = check_arena(rows, arena, start_life=life, full_life=180)
        life = min(180, final + 30)
    require(next(groups, None) is None, "unexpected additional arena")


def compare_queries(lines):
    """Only these logged gaps change the decision on identical geometry."""
    near = Counter()
    marginal = set()
    for line in lines:
        match = GATE.search(line)
        if match and 0 < float(match[4]) <= 10:
            t = int(match[1])
            near[t] += 1
            if not int(match[6]):
                marginal.add((t, int(match[2], 16)))
    return near, marginal


def inspect(log, trace, mode, *, player=42, on_wave=None):
    check_loading(log, True, "very-hard")
    allowance = MODES[mode]
    with log.open(encoding="utf-8", errors="replace") as stream:
        gates, hits, retained, unlocked = decisions(stream, allowance)
    bosses = []
    runs = pace = 0
    with log.open(encoding="utf-8", errors="replace") as stream:
        near, marginal = compare_queries(stream)
    with log.open(encoding="utf-8", errors="replace") as stream:
        for line in stream:
            if "[tf-select] boss=" in line:
                bosses.append(int(line.split("boss=")[1].split()[0]))
            if "[tf-run] arena=" in line:
                runs += 1
                require(f" player={player} " in line, f"expected player {player}")
            if "[tf-pace]" in line:
                pace += 1
                require("level=3 " in line, "difficulty changed")
    require(len(bosses) == 2, "expected two boss draws")
    require(runs >= 2 and pace, "missing player or pace evidence")
    verify_route(trace)
    damage = defaultdict(list)
    for event in audit(log, trace):
        damage[event["tick"]].append(event)
    summary = defaultdict(Counter)
    by_slot = Counter()
    for (arena, (attempt, wave)), group in groupby(
            arena_attempts(stream_rows(trace)), lambda item: (item[1]["arena"], item[0])):
        batch = [row for _, row in group]
        rows = [row for row in batch if row["phase"] == 0]
        counts = summary[arena, attempt]
        counts["end_hp"] = batch[-1]["hp"]
        counts["end_score"] = batch[-1]["score"]
        if batch[-1]["phase"] == 3:
            counts["defeat"] += 1
        if on_wave and rows:
            on_wave(rows, hits, gates)
        for j, row in enumerate(rows):
            if j and any(len(group) >= 3 for group in impacts(rows[j-1], row, hits[row["tick"]])):
                counts["triple_ticks"] += 1
        for name, tick in target_events(rows):
            counts[name] += 1
            print(mode, arena, attempt, wave, name, tick)
        # The throw signature is specific to Jun.
        for name, ticks in (evidence(rows, hits) if player == 42 else ()):
            if name == "throw":
                counts["throws"] += 1
                print(mode, arena, attempt, wave, name, ticks)
        late = review_wave(rows, gates, hits, unlocked, counts)
        if late:
            print(mode, arena, attempt, wave, "later same-move damage", late)
        for row in rows:
            t = row["tick"]
            counts["near_queries"] += near[t]
            for e in row["enemies"]:
                if (t, e["id"]) in gates:
                    by_slot[t, e["id"]] += 1
            for event in damage.pop(t, []):
                counts[event["path"]] += 1
                if event["path"] == "side":
                    key = t, row["enemies"][event["slot"]]["id"]
                    require(key in gates and False in gates[key], "unchecked secondary hit")
                    require(event["projected"] <= allowance + .2, "excess projected gap")
                    if key in marginal:
                        require(mode == "10mm", "unexpected nonzero gap")
                        counts["marginal_damage"] += event["damage"]
                        counts["marginal_hits"] += 1
                        print(mode, arena, attempt, wave, "positive gap", event)
    require(all(by_slot[key] == 1 for key in gates), "ambiguous query identity")
    require(not damage, "unmatched damage ticks")
    require(sum(c["queries"] for c in summary.values()) == sum(map(len, gates.values())),
            "unmatched overlap queries")
    print(mode, "retained", dict(retained))
    for key, counts in summary.items():
        print(mode, key, dict(counts))
        require(not counts["unlocked_recontacts"], "unchecked follow-through")
    for arena in (46, 15):
        totals = sum((c for (a, _), c in summary.items() if a == arena), Counter())
        require(totals["multi_ticks"], f"missing simultaneous damage in arena {arena}")
        if player == 42:
            require(totals["throws"] and totals["cycle"],
                    f"missing throw or cycle in arena {arena}")
        else:
            require(totals["queries"] and totals["skipped"], f"no filtering in arena {arena}")
    return bosses


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--strict", nargs=2, type=Path, required=True, metavar=("LOG", "TRACE"))
    parser.add_argument("--allow10", nargs=2, type=Path, required=True, metavar=("LOG", "TRACE"))
    args = parser.parse_args()
    require(args.strict[1].resolve() != args.allow10[1].resolve(), "duplicate trace")
    strict = inspect(*args.strict, "strict")
    relaxed = inspect(*args.allow10, "10mm")
    require(strict == relaxed, "boss draws differ")
    print("PASS matched Jun campaigns", strict)
