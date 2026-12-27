"""Check four saved chapter-one roster probes without launching the game.

From the repository root, run
    python QA/VerifyRoster.py p20feasy.log p20fdown2.log p20fhard.log p20fveryhard.log
Supply four Smoke.ps1 output logs in any order. Keep their original QA
folders with game.log, gameplay.jsonl and the isolated executable alongside
this script. Use --sha256 HEX to pin the expected build. To create new logs
use -Goal Observe -Difficulty NAME -RosterStep STEP for each case below.
This covers the opening only. A stage clear or a hit is not required.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import sys
from typing import NamedTuple


class Case(NamedTuple):
    level: str
    step: str
    fighter: int
    boss: int
    boss_costume: int
    models: str
    opening: int
    partner: int
    off_target: int


# Indexed by confirmed difficulty. The costume field belongs to the boss.
# UP chooses Combot, so player and soldier models can legitimately match.
# RIGHT reaches cell 11. Read the actual draw from the native pick, not
# the outcome of a previous random selection.
CASES = (
    Case("Easy", "UP", 49, 0, 1, "98/98/98/0", 150, 180, 4096),
    Case("Normal", "DOWN", 41, 3, 1, "82/98/98/6", 150, 90, 4096),
    Case("Hard", "LEFT", 14, 15, 1, "30/98/98/32", 100, 60, 2048),
    Case("VeryHard", "RIGHT", -1, -1, 0, "", 100, 60, 2048),
)


def require(ok, why):
    if not ok:
        raise ValueError(why)


def one(pattern, text, label):
    matches = re.findall(pattern, text, re.MULTILINE)
    require(len(matches) == 1, f"expected one {label}, found {len(matches)}")
    return matches[0]


def committed_selection(case, game):
    cell = {"UP": 53, "DOWN": 33, "LEFT": 9, "RIGHT": 11}[case.step]
    actual = one(r"\[tf-sel\] phase=2 [^\r\n]*?s0 st=19 cell=(\d+) picks=1\b", game, "roster cell")
    require(int(actual) == cell, f"incorrect cursor cell {actual}")

    def picked(side, count):
        tag = rf"\[tf-pick\] side {side} picks={count} "
        fields = one(tag + r"([^\r\n]+)", game, "committed pick")
        values = {key: int(v, 16) for key, v in re.findall(r"\b(148|14C|15C|160)=([A-F0-9]+)\b", fields)}
        mask = values["148"] << 32 | values["14C"]
        return mask, values["15C"], values["160"]

    before, model, _ = picked(0, 1)
    after, player, reserve = picked(0, 2)
    cpu, soldier, rival = picked(1, 2)
    require(model == player and reserve == soldier == 98, "mismatched committed models")
    available = (1 << 59) - 1
    selected = available ^ before
    require(bin(selected).count("1") == 1 and selected <= 1 << 58, "invalid player pick mask")
    require(after == before & ~(1 << 49), "incorrect player reserve mask")
    models = f"{model}/{reserve}/{soldier}/{rival}"
    fighter = selected.bit_length() - 1
    boss_bit = (available ^ cpu) & ~(1 << 49)
    require(0 <= boss_bit < 1 << 59 and bin(boss_bit).count("1") <= 1 and not cpu & (1 << 49),
            "invalid CPU pick mask")
    boss = boss_bit.bit_length() - 1 if boss_bit else 49
    if case.step == "RIGHT":
        costume = int(one(r"\[tf-select\] fighter=\d+ stage=1 boss=\d+ costume=(\d+)",
                          game, "boss costume"))
        require(costume in (1, 2), "unexpected route costume")
        return case._replace(fighter=fighter, boss=boss, boss_costume=costume, models=models)
    require((fighter, boss, models) == (case.fighter, case.boss, case.models), "unexpected committed roster")
    return case


def session(summary, game):
    # A successful pad file write alone says nothing about who actually loaded.
    # Require one uninterrupted selection and compare both independent logs.
    level = int(one(r"\[tf-select\] difficulty=(\d+)\b", game, "difficulty"))
    require(level < len(CASES), f"invalid difficulty {level}")
    case = committed_selection(CASES[level], game)
    expected = [
        "[tf-select] phase 1", "[tf-select] phase 2", "[tf-select] phase 3",
        f"[tf-select] difficulty={level}", "[tf-select] phase 4",
        f"[tf-select] fighter={case.fighter} stage=1 boss={case.boss} costume={case.boss_costume}",
        f"[tf-select] roster models={case.models}", "[tf-select] phase 5",
        "[tf-select] arena=11 cell=14", "[tf-select] phase 6",
        f"[tf-run] arena=11 player={case.fighter} score=0 life=130/130",
        f"[tf-pace] level={level} stageIndex=0 opening={case.opening} "
        f"partner={case.partner} hold=60 offTarget={case.off_target}",
        "[tf-stage] wave=2 phase=0 active=1 spawn=1 ko=0 hp=130",
    ]
    for label, text in (("game.log", game), ("Smoke output", summary)):
        tags = re.findall(r"\[tf-(?:select|run|pace|stage)\] [^\r\n\[]+", text)
        require(len(tags) == len(expected), f"{label} incomplete or multiple sessions")
        for actual, target in zip(tags, expected):
            require(actual.strip() == target, f"{label} expected {target}, got {actual}")

    def inputs(begin, end):
        section = game[game.index(begin):game.index(end)]
        return re.findall(r"\[input\] inject (\S+) at \+\d+ms hold \d+", section)

    require(inputs(expected[1], expected[2]) == [case.step, "A"], "incorrect roster input")
    directions = (["UP"], [], ["DOWN"], ["DOWN", "DOWN"])
    require(inputs(expected[2], expected[3]) == directions[level] + ["A"], "incorrect difficulty input")
    require(inputs(expected[9], expected[-1]) == ["RIGHT"], "missing forward hold")
    return case


def gameplay(case, summary, game, trace):
    # Observe requests 505 elapsed ticks. Join the console samples and native
    # CPU commands by absolute tick so a different trace cannot certify a run.
    require(len(trace) >= 506, "short Observe trace")
    first = trace[0]["tick"]
    console = re.findall(r"^tick=(\d+) arena=11 wave=(\d+) phase=(\d+) hp=(\d+) "
                         r"score=0 scroll=(\d+) clock=(\d+)$", summary, re.MULTILINE)
    for sample in console:
        tick, wave, phase, hp, scroll, clock = map(int, sample)
        require(0 <= tick-first < len(trace), f"missing console sample {tick}")
        r = trace[tick-first]
        require((wave, phase, hp, scroll, clock) ==
                (r["wave"], r["phase"], r["hp"], r["scroll"], r["frames"]),
                f"console and trace disagree at {tick}")
    require({s[2] for s in console} == {"0", "1"}, "missing GO or encounter sample")

    starts = []
    combat = 0
    for index, r in enumerate(trace):
        tick = first + index
        require(r["tick"] == tick and r["frames"] == 3600-index, f"tick or clock gap at {tick}")
        require(r["arena"] == 11 and r["chapter"] == 0 and not r["boss"] and
                0 < r["hp"] <= 130 and r["axes"] == [1, 0], f"invalid opening at {tick}")
        actors = r["enemies"]
        require(len(actors) == 4, f"missing slots at {tick}")
        live = [i for i, e in enumerate(actors) if e["live"]]
        if r["phase"] == 1:
            require(not combat and r["wave"] == 1 and not live and r["free"] and
                    r["target"] == -1, f"bad GO state at {tick}")
            continue
        enemy = actors[0]
        require(index and r["phase"] == 0 and r["wave"] == 2 and live == [0] and
                enemy["rank"] == 0 and enemy["hp"] == 15 and enemy["onStage"] and
                r["target"] == 0 and not r["free"] and r["generation"] == enemy["gen"] > 0,
                f"wrong encounter or lock at {tick}")
        if not combat:
            require(r["scroll"] >= 1536 and enemy["cpuDelay"] == case.opening,
                    "unexpected gate position or CPU opening delay")
        combat += 1
        if enemy["strike"] or enemy["sent"]:
            require(r["owner"] == 0 and enemy["command"] and r["playerInFrame"] and enemy["inFrame"],
                    f"unconfirmed or out-of-frame attack at {tick}")
            starts.append((tick, enemy["classicAttack"]))
    recorded = re.findall(r"\[classic-soldier\] tick=(\d+) slot=0 (?:model|palette)=9[89] "
                          r"rank=0 action=(\d+) entry=\d+\b", game)
    require(combat >= 400 and starts, "no sustained encounter or CPU attack")
    require(starts == [(int(t), int(a)) for t, a in recorded], "CPU log and trace disagree")
    return combat, len(starts)


def verify(path):
    summary = path.read_text(encoding="utf-8-sig")
    require(re.fullmatch(r"PASS Observe after \d+s", one(r"^PASS .*", summary, "pass marker")),
            "expected a completed Observe run")
    folder = one(r"^QA folder (.+)$", summary, "QA folder")
    name = re.split(r"[\\/]", folder)[-1]
    require(re.fullmatch(r"\d{8}-\d{6}-CF[\da-fA-F]{8}", name), "invalid QA folder")
    root = Path(__file__).resolve().parent / name
    digest = one(r"^Build ([0-9a-fA-F]{64})$", summary, "build digest").upper()
    sha = hashlib.sha256()
    with (root / (name.split("-")[-1] + ".exe")).open("rb") as exe:
        for block in iter(lambda: exe.read(1024 * 1024), b""):
            sha.update(block)
    require(sha.hexdigest().upper() == digest, "QA executable hash mismatch")
    game = (root / "game.log").read_text(encoding="utf-8", errors="replace")
    case = session(summary, game)
    with (root / "gameplay.jsonl").open("rb") as stream:
        trace = [json.loads(line) for line in stream]
    result = gameplay(case, summary, game, trace)
    return case, digest, result


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("logs", metavar="LOG", type=Path, nargs=4)
    parser.add_argument("--sha256", help="required executable hash for all four recordings")
    args = parser.parse_args()
    expected = args.sha256 and args.sha256.upper()
    results = {}
    for path in args.logs:
        try:
            case, digest, result = verify(path)
            if expected is None:
                expected = digest
            require(digest == expected, f"expected build {expected}, got {digest}")
            require(case.level not in results, f"duplicate {case.level} probe")
            results[case.level] = (case, result)
        except (OSError, ValueError, TypeError, KeyError, IndexError) as error:
            print(f"FAIL {path}: {error}", file=sys.stderr)
            return 1
    for preset in CASES:
        case, (ticks, attacks) = results[preset.level]
        print(f"{case.level:8} {case.step:5} player={case.fighter} boss={case.boss} "
              f"bossCostume={case.boss_costume} combatTicks={ticks} attacks={attacks}")
    print(f"PASS four roster openings on {expected}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
