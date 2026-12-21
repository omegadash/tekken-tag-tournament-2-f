"""Join a Jun reach capture to the renderer by swap marker and camera constants.

A pose tag describes what was published before submission. Measure the
pipeline offset from changing view matrices before using it as a pose ID.
"""
import argparse
from collections import Counter, defaultdict
import json
import math
from pathlib import Path
import re
import struct

from check_force_alignment import clearance
from check_force_jun_reach import BODY, KICK, samples, spheres, swept_gap
from check_force_overlap import decisions
from check_force_kick_segments import analyze, gate_gaps
from check_force_pair import require
from check_force_recovery_reach import HIT


def captures(folder):
    frames = {}
    for file in folder.glob("pose_*.bmp"):
        m = re.fullmatch(r"pose_(\d+)_swap_(\d+)_present_(\d+)\.bmp", file.name)
        require(m and file.stat().st_size == 54+1280*720*4, f"bad capture {file.name}")
        tick, swap, present = map(int, m.groups())
        require(tick not in frames, f"duplicate pose tag {tick}")
        frames[tick] = swap, present, file
    require(frames, "no captures")
    return frames


def cameras(path, frames):
    published = {}
    draws = defaultdict(set)
    selected = {v[1] for v in frames.values()}
    with path.open() as stream:
        for line in stream:
            if not line.endswith("\n"):
                print("Ignoring unfinished final camera record")
                break
            r = json.loads(line)
            if r["type"] == "publish":
                published[r["tick"]] = r
            elif r["type"] == "draw" and r["frame"] in selected:
                draws[r["frame"]].add(tuple(r["vp"]))
    return published, draws


def offsets(frames, published, draws):
    votes = Counter()
    for tag, (_, present, _) in frames.items():
        candidates = [d for d in range(-5,6) if tag+d in published
                      and tuple(published[tag+d]["vp"]) in draws[present]]
        if len(candidates) == 1:
            votes[candidates[0]] += 1
    return votes


def project(cam, point):
    eye = cam["eye"]
    delta = [x-y for x,y in zip(point, eye)]
    direction = [x-y for x,y in zip(cam["target"], eye)]
    length = math.hypot(*direction)
    fx,fy,fz = (x/length for x in direction)
    plane = math.hypot(fx,fz)
    rx,rz = -fz/plane, fx/plane
    x,y,z = delta
    depth = x*fx + y*fy + z*fz
    require(depth > 100, "point behind camera")
    px,py = [struct.unpack("<f",struct.pack("<I",cam["projection"][i]))[0] for i in (0,5)]
    return (640+640*px*(x*rx+z*rz)/depth,
            360-360*py*(-x*rz*fy+y*(rz*fx-rx*fz)+z*rx*fy)/depth,
            360*py/depth)


def screen_gap(cam, leg, guard, links=KICK):
    def circles(joints, links):
        for _,_,r,center in spheres(joints,links):
            x,y,scale = project(cam,center)
            yield x,y,r*scale
    body = list(circles(guard,BODY))
    return min(math.hypot(x-u,y-v)-r-s for x,y,r in circles(leg,links) for u,v,s in body)

def contacts(log):
    by_tick = defaultdict(list)
    with log.open(errors="replace") as stream:
        for line in stream:
            h = HIT.search(line)
            if h and h[1] == "side" and int(h[6],16) and h[3] != h[6]:
                by_tick[int(h[5])].append((int(h[2],16), int(h[3],16), float(h[4]), int(h[6],16)))
    return by_tick


def hits(prefix, controls=False, segments=False):
    log = prefix.with_suffix(".log")
    with log.open(errors="replace") as stream:
        require(any("[tf-run]" in line and " player=42 " in line for line in stream),
                "expected Jun")
    events = contacts(log)
    with log.open(errors="replace") as stream:
        gates, _, _, _ = decisions(stream, 0)
    logged = gate_gaps(log) if segments else {}
    prev = None
    for row, _, poses, queries in samples(prefix.with_suffix(".reach"), prefix.with_suffix(".jsonl"), allow_partial_tail=True):
        t = row["tick"]
        for src,dst,radius,primary in events.get(t, []):
            if row["shapes"] != 2 or row["posture"] != 26 or not 26 <= row["frame"] <= 30:
                continue
            i = next(i for i,e in enumerate(row["enemies"]) if e["id"] == dst)
            old, new = prev["enemies"][i], row["enemies"][i]
            damage = old["hp"] - new["hp"]
            if damage < 0 or (damage == 0 and (not controls or radius < 2600)):
                continue
            if not new["live"] or old["gen"] != new["gen"]:
                continue
            require(prev["tick"] == t-1 and old["id"] == dst, "stale defender")
            require(False in gates.get((t,dst), ()), "unchecked side hit")
            matches = [data for actor,data in queries if actor == dst]
            require(matches, f"{t} missing secondary geometry")
            if segments:
                require(sum(other == dst for _,other,_,_ in events[t]) == 1 and len(matches) == 1 and gates[t,dst] == [False] and
                        len(logged[t,dst]) == 1 and logged[t,dst][0][0] == primary,
                        f"{t} ambiguous secondary query")
            root,attack,hurt = matches[0]
            require(abs(math.dist(root[:3], root[3:])-radius) < .2, "root mismatch")
            pairs = [(poses[k,src],poses[k,dst]) for k in (t-2,t-1)]
            err = max(math.dist(j[19],p) for (j,_),p in zip(pairs,(attack[0][:3],attack[0][3:])))
            detail = None
            if segments and err <= .01:
                detail = analyze(row, new, matches[0], pairs, logged[t,dst][0][1])
            yield radius,t,row["frame"],damage,clearance(attack,hurt),err,pairs,poses,src,dst,detail
        prev = row

def synchronized(tick, frames, published, draws, offset):
    window = []
    for k in range(tick-2, tick+1):
        tag = k-offset
        require(tag in frames and k in published, f"missing capture for pose {k}")
        swap, present, path = frames[tag]
        if window:
            require((swap, present) == (window[-1][0]+1, window[-1][1]+1),
                    "nonconsecutive swaps or presents")
        require(tuple(published[k]["vp"]) in draws[present], f"camera mismatch {present}")
        window.append((swap, present, path))
    return window


def review_event(tick, radius, damage, window, pub, poses, src, dst):
    frames = []
    for k,(swap,present,path) in enumerate(window, tick-2):
        a,b = poses[k,src], poses[k,dst]
        points = [{j:[round(x,1) for x in project(pub[k], point)[:2]]
                   for j,point in actor.items()} for actor in (a,b)]
        frames.append(dict(pose=k, swap=swap, present=present, src="frames/"+path.name,
                           gap=round(screen_gap(pub[k],a,b),1), joints=points))
    return dict(tick=tick, radius=radius, damage=damage, frames=frames)


def write_review(folder, events, controls, segments=False):
    template = Path(__file__).with_name("force_reach_review.html").read_text(encoding="utf-8")
    output = template.replace("EVENT_DATA", json.dumps(events, allow_nan=False))
    output = output.replace("LINK_DATA", json.dumps(BODY))
    name = "comparison.html" if controls else "review.html"
    if segments:
        name = "segments.html"
    with (folder/name).open("x", encoding="utf-8") as stream:
        stream.write(output)


def check(prefix, review=False, controls=False, segments=False):
    controls = controls or segments
    events = []
    frames = captures(prefix.parent/"frames")
    pub, draw = cameras(prefix.with_suffix(".camera"), frames)
    votes = offsets(frames, pub, draw)
    print("frames", len(frames), "unique camera offsets", dict(votes))
    require(len(votes) == 1 and sum(votes.values()) >= 10, "ambiguous timing")
    offset = next(iter(votes))
    covered = rejected = missing = comparisons = 0
    counts = Counter()
    for radius,t,frame,hp,native,err,pairs,poses,src,dst,detail in hits(prefix, controls, segments):
        if err > .01:
            rejected += 1
            print("excluded", t, "ankle mismatch", round(err,2))
            continue
        if any(k-offset not in frames for k in range(t-2,t+1)):
            missing += 1
            print("excluded", t, "incomplete capture window")
            continue
        window = synchronized(t, frames, pub, draw, offset)
        gaps = [round(screen_gap(pub[k], poses[k,src], poses[k,dst]),1)
                for k in range(t-2,t+1)]
        print(t, hex(dst), "frame", frame, "damage", hp, "roots", radius,
              "native", round(native,1), "swept", round(swept_gap(pairs,3),1),
              "projected pixels", gaps, window[-1][2].name)
        if detail:
            group = "control" if not hp else "clear" if min(gaps) > 0 else "overlap"
            counts[group, "hip-to-ankle only" if detail["onlySecond"] else "review both"] += 1
            detail["body"] = [round(screen_gap(pub[k], poses[k,src], poses[k,dst], BODY), 1)
                              for k in range(t-2,t+1)]
            print(" ", group, "ankle above guard", detail["above"],
                  "native / strict / side (mm)", detail["gaps"],
                  "thigh", detail["thigh"], "torso", detail["torso"], "body px", detail["body"])
        if review:
            event = review_event(t,radius,hp,window,pub,poses,src,dst)
            if detail:
                # Reproject the earlier ankle through the sweep END camera.
                detail["start"] = project(pub[t-1], poses[t-2,src][19])[:2]
                event.update(segments=detail, frame=frame, group=group)
            events.append(event)
        if hp:
            covered += 1
        else:
            comparisons += 1
    require(covered, "no synchronized damaging kick")
    if review:
        write_review(prefix.parent, events, controls, segments)
    if segments:
        print("Segments in order: sweep, hip-ankle, thigh, shin, hip point. None = no height overlap.")
        print(dict(counts))
    print("PASS verified windows", covered, "controls", comparisons, "excluded", rejected+missing)
    return counts


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("prefix", type=Path, help="capture path without extension")
    parser.add_argument("--review", action="store_true", help="write a private local review.html")
    parser.add_argument("--controls", action="store_true",
                        help="include zero-damage contacts at 2600 mm and beyond")
    parser.add_argument("--segments", action="store_true",
                        help="audit Jun's two attack segments and include controls, review writes segments.html")
    args = parser.parse_args()
    check(args.prefix, args.review, args.controls, args.segments)
