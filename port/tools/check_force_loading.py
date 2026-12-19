"""Check a Force replay with TTT2_TF_SELDIAG=1 and TTT2_TF_DIAG=1.

Run with a single launch log. Add --transfer for a full Tulip clear and
second arena entry. This checks native selection state, not audible output.
"""
import argparse
from pathlib import Path
import re


LEVELS = ("easy", "normal", "hard", "very-hard")


def check(path, transfer, difficulty=None):
    arenas = [(46, 0), (15, 4600)] if transfer else [(46, 0)]
    index = 0
    fighter = None
    chosen = None
    verified_pace = False
    state = "waiting"
    with path.open(encoding="utf-8", errors="replace") as stream:
        for number, line in enumerate(stream, 1):
            def require(condition, message):
                if not condition:
                    raise ValueError(f"{path}:{number}: {message}")

            arena, score = arenas[index]
            require("[tf-select] gave up" not in line and "return to select timed out" not in line,
                    "selection timed out")
            if difficulty is not None and "[tf-select] difficulty=" in line:
                require(chosen is None and index == 0, "unexpected second difficulty prompt")
                chosen = int(line.split("difficulty=")[1])
                require(chosen == LEVELS.index(difficulty), "wrong difficulty confirmed")
            if "[tf-select] boss=" in line:
                require(difficulty is None or chosen is not None, "roster drawn before confirmation")
                require(state == "waiting", "unexpected second draw")
                state = "confirmed"
                continue
            if state == "waiting":
                continue
            if "[tf-sel]" in line:
                require("s1 st=32 " not in line and "s1 st=33 " not in line,
                        "CPU picker opened")
            if "[tf-select] roster models=" in line:
                require(state == "confirmed", "unexpected roster registration")
                models = list(map(int, line.split("models=")[1].split("/")))
                require(len(models) == 4 and models[1:3] == [98, 98] and
                        all(0 <= m < 139 for m in models), "invalid roster")
                state = "registered"
            if "[tf-select] arena=" in line:
                require(state == "registered" and f"arena={arena} " in line, "wrong stage selection")
                state = "loading"
            run = re.search(r"\[tf-run\] arena=(\d+) player=(\d+) score=(\d+) life=(\d+)/(\d+)", line)
            if run:
                actual, player, points, life, full = map(int, run.groups())
                require(state == "loading" and actual == arena and points == score, "bad run entry")
                require(0 < life <= full and (index or life == full), "unexpected life")
                require(fighter is None or fighter == player, "fighter changed during transfer")
                fighter = player
                state = "spawn"
                verified_pace = False
            if difficulty is not None and "[tf-pace]" in line:
                require(state == "spawn" and f"level={chosen} " in line, "run difficulty changed")
                verified_pace = True
            if state == "spawn" and "[tf-stage]" in line:
                require(difficulty is None or verified_pace, "missing difficulty at spawn")
                if arena == 46:
                    require("wave=1 phase=0 active=1 spawn=1 ko=0 " in line, "missing Tulip lead")
                    state = "partner"
                    continue
                require("wave=1 phase=0 active=9 spawn=9 ko=0 " in line, "missing opening pair")
            elif state == "partner" and "[tf-stage]" in line:
                require("wave=1 phase=0 active=9 spawn=8 ko=0 " in line or
                        "wave=1 phase=0 active=8 spawn=8 ko=1 " in line, "missing delayed Combot")
            else:
                continue
            print(f"PASS arena {arena}, player {fighter}, score {score}, opening pair entered")
            index += 1
            if index == len(arenas):
                return
            state = "waiting"
    raise ValueError(f"{path}: incomplete replay at arena {arenas[index][0]} ({state})")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("--transfer", action="store_true")
    parser.add_argument("--difficulty", choices=LEVELS)
    args = parser.parse_args()
    check(args.log, args.transfer, args.difficulty)
