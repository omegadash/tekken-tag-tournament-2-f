"""Audit strict Very Hard Kazuya and Feng campaigns with private pad transcripts.

Input windows measure exposure. A buffered command may resolve later, so
also count distinct player move values at contact-backed HP drops.
"""
import argparse
from ast import literal_eval
from collections import Counter, defaultdict
from pathlib import Path

from check_force_interactions import impacts
from check_force_overlap_campaigns import inspect
from check_force_pair import require


def style(commands):
    buttons = tuple(c.split()[0].replace("LEFT", "D").replace("RIGHT", "D")
                    for c in commands)
    return {("D", "A+B", "X"): "double_kick",
            ("X", "Y") * 3: "alternating",
            ("X", "X", "Y"): "string",
            ("D+B", "A", "Y"): "mixed",
            ("D", "D+Y", "D+X"): "advance"}.get(buttons)


def windows(lines):
    result = {}
    for line in lines:
        if not line[:1].isdigit():
            continue
        _, tick, wave, phase, _, hp, commands = line.split(maxsplit=6)
        if int(phase) == 0:
            result[int(tick)] = int(wave), int(hp), style(literal_eval(commands))
    return result


class Coverage:
    def __init__(self, inputs):
        self.inputs = inputs
        self.blocks = defaultdict(Counter)
        self.damage = defaultdict(Counter)
        self.moves = defaultdict(set)
        self.queries = defaultdict(Counter)
        self.boss_ticks = Counter()

    def wave(self, rows, hits, gates):
        arena = rows[0]["arena"]
        label = None
        for i, row in enumerate(rows):
            tick = row["tick"]
            if tick in self.inputs:
                wave, hp, label = self.inputs[tick]
                require((wave, hp) == (row["wave"], row["hp"]), "pad trace mismatch")
                start = tick
                if label:
                    self.blocks[arena][label] += 1
            queries = sum(len(gates.get((tick, e["id"]), ())) for e in row["enemies"])
            if row["wave"] == 5:
                require(not queries, "secondary gate in solo boss fight")
            if label and 0 < tick - start <= 80:
                self.queries[arena][label] += queries
            if i and impacts(rows[i-1], row, hits[tick]):
                if row["wave"] == 5:
                    self.boss_ticks[arena] += 1
                self.moves[arena].add(row["move"])
                if label and 0 < tick - start <= 80:
                    self.damage[arena][label] += 1

    def check(self, player):
        for arena in (46, 15):
            print(player, arena, "blocks", dict(self.blocks[arena]), "damage windows",
                  dict(self.damage[arena]), "queries", dict(self.queries[arena]),
                  "distinct moves", len(self.moves[arena]), "boss ticks", self.boss_ticks[arena])
            require(self.boss_ticks[arena], "missing boss damage")
            require(len(self.moves[arena]) >= 2, "missing move variety")
            require(self.damage[arena]["advance"], "missing advancing contact")
        totals = sum(self.damage.values(), Counter())
        styles = ("double_kick", "alternating") if player == 14 else ("string", "mixed")
        require(all(totals[s] for s in styles), "missing style window damage")
        queries = sum(self.queries.values(), Counter())
        require(all(queries[s] for s in styles), "missing style window queries")


def campaign(paths, player):
    log, trace, pad = paths
    coverage = Coverage(windows(pad.read_text(encoding="utf-8").splitlines()))
    bosses = inspect(log, trace, "strict", player=player, on_wave=coverage.wave)
    coverage.check(player)
    return bosses


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("kazuya", "feng"):
        parser.add_argument("--" + name, nargs=3, required=True, type=Path,
                            metavar=("LOG", "TRACE", "PAD"))
    args = parser.parse_args()
    first = campaign(args.kazuya, 14)
    second = campaign(args.feng, 29)
    require(len(set(first + second)) >= 2, "expected different bosses")
    print("PASS strict campaigns", first, second)
