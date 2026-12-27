"""Cut private Smoke replay files into silent, chaptered Classic highlight reels.

Call with --ffmpeg PATH --plan shots.json --out Highlights. The plan is a JSON
array of objects with keys version, title, place, caption and shots. Each shot
has a source folder (relative to the plan), start and duration in seconds.
Use --only 27 or --only 37 for a preview. Full reels cover 21-30 or 31-40.
Use a separate output directory for each reel to preserve its index.
"""

import argparse
import csv
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

from PIL import Image, ImageDraw, ImageFont

FPS = 30
WIDTH, HEIGHT = 1280, 864
SERIES = (21, 31)


def series_start(version):
    for first in SERIES:
        if first <= version < first + 10:
            return first
    raise ValueError(f"Unsupported Classic number {version}")

INK = "#0d141e"
GOLD = "#ffbc48"
WHITE = "#f3f6fb"
CYAN = "#7bd9ef"


def digest(path):
    with path.open("rb") as stream:
        h = hashlib.sha256()
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            h.update(block)
        return h.hexdigest()


def frames(seconds):
    return round(FPS * float(seconds))


def matte(entry, dest):
    version = entry["version"]
    im = Image.new("RGB", (WIDTH, HEIGHT), INK)
    d = ImageDraw.Draw(im)
    fonts = Path(os.environ.get("WINDIR", "C:/Windows")) / "Fonts"

    def put(x, y, value, size, color, limit, face="seguisb", right=False):
        font = ImageFont.truetype(str(fonts / (face + ".ttf")), size)
        if not value.strip() or "\n" in value or d.textlength(value, font=font) > limit:
            raise ValueError(f"Missing or oversized text for Classic {version} {value!r}")
        d.text((x, y), value, font=font, fill=color, anchor="rm" if right else "lm")

    # Leave all 1280 x 720 pixels, including the bottom enemy HUD, visible.
    d.polygon([(0, 0), (206, 0), (185, 76), (0, 76)], fill=GOLD)
    put(22, 38, "CLASSIC", 21, INK, 90, "seguibl")
    put(118, 36, str(version), 40, INK, 63, "seguibl")
    put(226, 36, entry["title"], 34, WHITE, 643, "segoeuib")
    put(1250, 26, entry["place"].upper(), 19, CYAN, 368, right=True)
    for i in range(10):
        left = 1003 + 25 * i
        tint = GOLD if i == version - series_start(version) else "#446175"
        d.rectangle((left, 50, left + 20, 54), fill=tint)
    d.rectangle((0, 74, WIDTH, 75), fill="#30404e")
    d.rectangle((0, 796, WIDTH, 797), fill="#30404e")
    d.rectangle((28, 818, 32, 841), fill=GOLD)
    put(51, 828, entry["caption"], 24, WHITE, 1188)
    im.save(dest)


def run(exe, *args, cwd=None):
    return subprocess.run([exe, "-nostdin", "-hide_banner", "-loglevel", "error",
                           "-xerror", *args], cwd=cwd, check=True, stdout=subprocess.PIPE).stdout


def check(exe, path, expected):
    # Decode every frame. Reading the last progress line also catches
    # truncated inputs that happen to have a valid container.
    report = run(exe, "-threads", "2", "-i", path, "-map", "0:v:0",
                 "-progress", "pipe:1", "-fps_mode", "passthrough", "-f", "null", "-")
    counts = re.findall(rb"^frame=(\d+)", report, re.M)
    if not counts or int(counts[-1]) != expected:
        raise ValueError(f"Expected {expected} frames in {path.name}, found {counts[-1:]}")


def join(exe, work, paths, output, metadata=None):
    # Names in this list are generated locally, never read from the plan.
    listing = work / "cuts.txt"
    listing.write_text("".join(f"file '{p.name}'\n" for p in paths), encoding="ascii")
    add = ["-i", metadata, "-map_metadata", "1", "-map_chapters", "1"] if metadata else []
    run(exe, "-y", "-f", "concat", "-safe", "1", "-i", listing,
        *add, "-map", "0:v:0", "-c", "copy", "-an", "-movflags", "+faststart", output)


def timing(source, start, length):
    # Never cover up a missing scene with duplicated video frames.
    # Older captures can log the *first* skipped frame in the index
    # column. Use elapsed time to check both formats consistently.
    end = start + length
    with (source / "replay.csv").open(newline="", encoding="utf-8-sig") as log:
        times = [int(row["elapsed_ms"]) for row in csv.DictReader(log)]
    if not times or end > (times[-1] * FPS // 1000) + 2:
        raise ValueError(f"Shot extends beyond capture in {source.name}")
    gaps = [right - left for left, right in zip([0] + times, times)
            if right * FPS > start * 1000 and left * FPS < end * 1000]
    if not gaps or min(gaps) < 0 or max(gaps) > 350:
        raise ValueError(f"Check capture timing in {source.name}, largest gap {max(gaps, default=0)} ms")
    return max(gaps)


def render(exe, entry, base, work):
    version = entry["version"]
    title = work / f"title-{version}.png"
    matte(entry, title)
    cuts = []
    shots = []
    for i, shot in enumerate(entry["shots"]):
        source = (base / shot["source"]).resolve(strict=True)
        replay = source / "replay.mp4"
        start, length = frames(shot["start"]), frames(shot["duration"])
        if start < 0 or length <= 0:
            raise ValueError(f"Invalid time range for {replay}")
        gap = timing(source, start, length)
        builds = [p for p in source.glob("CF*.exe") if re.fullmatch(r"CF[0-9a-f]{8}\.exe", p.name)]
        if len(builds) != 1:
            raise ValueError(f"Missing unique Smoke executable in {source}")
        dest = work / f"v{version}-{i}.mp4"
        # A single still matte surrounds the footage. No retiming, audio,
        # interpolation or changes to the game field.
        run(exe, "-y", "-threads", "2", "-ss", f"{start / FPS:.6f}", "-i", replay,
            "-i", title, "-filter_complex_threads", "2",
            "-filter_complex", "[1:v]format=yuv420p,split=2[title][footer];[0:v]pad=1280:864:0:76[game];"
            "[title]crop=1280:76:0:0[top];[game][top]overlay=0:0[partial];"
            "[footer]crop=1280:68:0:796[bottom];[partial][bottom]overlay=0:796,setsar=1[out]",
            "-map", "[out]", "-frames:v", str(length), "-an", "-c:v", "libx264",
            "-threads", "3", "-preset", "veryfast", "-crf", "17", "-pix_fmt", "yuv420p",
            "-movflags", "+faststart", dest)
        cuts.append(dest)
        shots.append(dict(shot, start_frame=start, frames=length, build=digest(builds[0]),
                          max_gap_ms=gap, replay_sha256=digest(replay)))
    if not cuts:
        raise ValueError(f"Missing footage for Classic {version}")
    final = work / f"Classic-{version}.mp4"
    if len(cuts) == 1:
        cuts[0].replace(final)
    else:
        join(exe, work, cuts, final)
    count = sum(s["frames"] for s in shots)
    check(exe, final, count)
    return dict(entry, shots=shots, frames=count, file=final.name, sha256=digest(final), fps=FPS)


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--plan", type=Path, required=True)
    cli.add_argument("--out", type=Path, default=Path("Highlights"))
    cli.add_argument("--ffmpeg", default="ffmpeg")
    cli.add_argument("--only", type=int, choices=range(SERIES[0], SERIES[-1] + 10))
    args = cli.parse_args()
    exe = shutil.which(args.ffmpeg)
    if not exe:
        cli.error("Provide a local FFmpeg executable with libx264")
    plan = json.loads(args.plan.read_text(encoding="utf-8-sig"))
    if not plan or not isinstance(plan, list):
        cli.error("Supply a nonempty JSON array of chapters")
    first = series_start(args.only or plan[0]["version"])
    last = first + 9
    wanted = [args.only] if args.only else list(range(first, last + 1))
    entries = [e for e in plan if not args.only or e["version"] == args.only]
    if [e["version"] for e in entries] != wanted:
        cli.error("Supply each requested chapter once in ascending order")
    out = args.out.resolve()
    if not args.only and (out / "index.json").is_file():
        previous = json.loads((out / "index.json").read_text(encoding="utf-8"))
        if not previous or previous[0]["file"] != f"Classic-{first}.mp4":
            cli.error("Choose a different --out folder to preserve the existing reel")
    if args.only:
        out = out / "Previews"
    out.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=out) as tmp:
        work = Path(tmp)
        index = []
        builds = set()
        chapters = [";FFMETADATA1", f"title=Classic {first} through {last}"]
        cursor = 0
        for entry in entries:
            item = render(exe, entry, args.plan.parent, work)
            for shot in item["shots"]:
                folder = (args.plan.parent / shot["source"]).resolve()
                shot["source"] = Path(os.path.relpath(folder, out)).as_posix()
            builds.update(shot["build"] for shot in item["shots"])
            if len(builds) != 1:
                raise ValueError("All recordings must use the same build for this reel")
            item["start_frame"] = cursor
            index.append(item)
            title = re.sub(r"([\\=;#])", r"\\\1", entry["title"])
            end = cursor + item["frames"]
            chapters.extend(["[CHAPTER]", f"TIMEBASE=1/{FPS}", f"START={cursor}", f"END={end}",
                             f"title=Classic {entry['version']} - {title}"])
            print(item["file"], item["frames"], "frames", flush=True)
            cursor = end
        outputs = [work / item["file"] for item in index]
        if not args.only:
            meta = work / "chapters.txt"
            meta.write_text("\n".join(chapters) + "\n", encoding="utf-8")
            reel = work / f"Classic-{first}-{last}.mp4"
            join(exe, work, outputs, reel, meta)
            check(exe, reel, cursor)
            print(reel.name, cursor, "frames", digest(reel), flush=True)
            manifest = work / "index.json"
            manifest.write_text(json.dumps(index, indent=2) + "\n", encoding="utf-8")
            outputs += [reel, manifest]
        for file in outputs:
            file.replace(out / file.name)


if __name__ == "__main__":
    main()
