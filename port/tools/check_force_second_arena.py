"""Check the second arena on a full M14.5+ launch log and gameplay trace.

Report each attempt separately. Only a complete winning attempt supplies
coverage for --wake. Keep any pressure issues from earlier attempts visible.
"""
import argparse
import json
from itertools import groupby
from pathlib import Path

from check_force_encounters import check_wave
from check_force_late_pressure import measure
from check_force_loading import check as check_loading, LEVELS
from check_force_pair import require


def arena_rows(rows):
    """Validate the first transfer, retaining the arena boundary in the trace."""
    previous = full_life = None
    started = lost = False
    for row in rows:
        if not started and row["arena"] == 46:
            if full_life is None:
                require(row["wave"] == 1 and row["phase"] == 0 and row["score"] == 0,
                        "missing run start")
                full_life = row["hp"]
            previous = row
            continue
        require(row["arena"] == 15, "unexpected arena change")
        if not started:
            require(previous and previous["phase"] == 2 and previous["wave"] == 5
                    and previous["score"] == 4600 and previous["hp"] > 0, "missing Tulip clear")
            expected = min(full_life, previous["hp"] + 30)
            require(row["hp"] == expected, "incorrect transfer life")
            started = True
        if lost and row["phase"] != 3:
            require(row["hp"] == full_life, "retry did not restore full life")
        lost = row["phase"] == 3
        yield row
    require(started, "second arena missing")


def attempts(rows):
    """Split after a loss even if the retry starts in the same wave."""
    attempt = 1
    lost = False
    for r in rows:
        if lost and r["phase"] != 3:
            attempt += 1
            lost = False
        if r["phase"] == 3:
            lost = True
        yield (attempt, r["wave"]), r


def pressure(rows):
    require(all("wakeProtected" in r and all("autoRunAttack" in e for e in r["enemies"])
                for r in rows), "missing M14.5 guard telemetry")
    result = measure(r for r in rows if r["phase"] == 0)
    result["protected_ticks"] = sum(r["wakeProtected"] for r in rows)
    for r in rows:
        if r["phase"] == 0 and r["posture"] in (12, 14, 20) and not r["wakeProtected"]:
            result["review"].append((r["tick"], "unprotected knockdown"))
    result["losses_40"] = [r["tick"] for p, r in zip(rows, rows[1:]) if p["hp"] - r["hp"] == 40]
    return result


def check_arena(rows, arena, wake=False, start_life=None, full_life=None):
    base = 0 if arena == 46 else 4600
    attempt = 0
    finished = False
    issues = []
    groups = groupby(attempts(rows), lambda item: item[0])
    for (number, wave), group in groups:
        batch = [r for _, r in group]
        if attempt != number:
            require(not finished and wave == 1 and batch[0]["phase"] == 0
                    and batch[0]["score"] == base, "bad arena start")
            life = start_life if number == 1 else full_life
            require(life is None or batch[0]["hp"] == life, "incorrect opening or retry life")
            attempt = number
            expected = 1
            windows = []
        require(wave == expected and wave <= 5, "skipped or repeated wave")
        expected += 1
        stats = pressure(batch)
        print("attempt", attempt, "wave", wave, json.dumps(stats))
        issues.extend(stats["review"])
        if wave >= 3:
            windows.extend(stats["walk_to_strike"])
        if batch[-1]["phase"] != 3:
            check_wave(arena, wave, batch)
            finished = wave == 5
    require(finished and batch[-1]["hp"] > 0, "missing arena clear")
    require(not issues, f"review pressure events {issues}")
    if wake:
        require(windows, "no late floor recovery on the winning attempt")
    print("PASS arena", arena, "attempts", attempt, "score", base + 4600,
          "HP", batch[-1]["hp"], "late recovery windows", windows)
    return batch[-1]["hp"]


def check(rows, wake=False):
    check_arena(arena_rows(rows), 15, wake)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("trace", type=Path)
    parser.add_argument("--difficulty", choices=LEVELS, required=True)
    parser.add_argument("--wake", action="store_true")
    args = parser.parse_args()
    check_loading(args.log, True, args.difficulty)
    with args.trace.open(encoding="utf-8") as stream:
        check((json.loads(line) for line in stream if line.strip()), args.wake)
