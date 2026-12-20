"""Check paired Very Hard campaigns from selection through both boss clears."""
import argparse
import json
import re
from itertools import groupby
from pathlib import Path

from check_force_loading import check as check_loading
from check_force_pair import require
from check_force_second_arena import check_arena


def selection(lines):
    bosses, entries, clears = [], [], []
    for line in lines:
        clear = re.search(r"\[tf-stage\] wave=5 phase=2 active=0 spawn=0 ko=14 hp=(\d+)", line)
        if clear:
            clears.append(int(clear.group(1)))
        if "[tf-pace]" in line:
            require("level=3 " in line, "Very Hard pacing changed")
        if "[tf-select] boss=" in line:
            bosses.append(int(line.split("boss=")[1].split()[0]))
        match = re.search(r"\[tf-run\] arena=(\d+) player=(\d+) score=(\d+) life=(\d+)/(\d+)", line)
        if match:
            entries.append(tuple(map(int, match.groups())))
    require(len(bosses) == 2 and [e[0] for e in entries] == [46, 15], "expected two arena draws")
    require(entries[0][1] == entries[1][1], "fighter changed")
    require(entries[0][4] == entries[1][4], "life cap changed")
    require(len(clears) == 2, "missing boss clear in log")
    return entries, bosses, clears


def coverage(results):
    require(len({player for player, _ in results}) >= 2, "need different fighters")
    for i, arena in enumerate((46, 15)):
        require(len({bosses[i] for _, bosses in results}) >= 2,
                f"need different bosses in arena {arena}")


def campaign(log, trace):
    check_loading(log, True, "very-hard")
    with log.open(encoding="utf-8", errors="replace") as stream:
        entries, bosses, clears = selection(stream)
    with trace.open(encoding="utf-8") as stream:
        rows = (json.loads(line) for line in stream if line.strip())
        groups = groupby(rows, lambda row: row["arena"])
        expected = entries[0][4]
        for entry, boss, clear in zip(entries, bosses, clears):
            arena, player, _, life, full = entry
            actual, group = next(groups, (None, None))
            require(actual == arena and life == expected, "unexpected arena or transfer life")
            print("player", player, "arena", arena, "boss", boss)
            hp = check_arena(group, arena, start_life=life, full_life=full)
            require(hp == clear, "log and trace disagree on boss clear life")
            expected = min(full, hp + 30)
        require(next(groups, None) is None, "unexpected extra arena")
    return player, bosses


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", nargs=2, action="append", type=Path, required=True,
                        metavar=("LOG", "TRACE"))
    runs = parser.parse_args().run
    require(len({trace.resolve() for _, trace in runs}) == len(runs), "duplicate trace")
    results = [campaign(*run) for run in runs]
    coverage(results)
    print("PASS Very Hard", results)
