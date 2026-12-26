"""Check live host traces against the supplied US Force tables. No game writes."""
import argparse
import json
import re
import sys
from pathlib import Path
from itertools import groupby

def require(ok, msg):
    if not ok:
        raise ValueError(msg)

def read_trace(path):
    with path.open('rb') as stream:
        for line in stream:
            if not line.endswith(b'\n'):
                break
            yield json.loads(line)

def soldier_entries(log):
    """Direct entry decisions, independent of the post-simulation trace."""
    entries = {}
    for match in re.finditer(r"^\[classic-soldier\] tick=(\d+) slot=(\d+) (?:model|palette)=(\d+) "
                             r"rank=(\d+) action=(\d+) entry=(\d+)", log, re.M):
        tick, slot, model, rank, action, entry = map(int, match.groups())
        require(slot in (0, 1) and model in (98, 99), f"Unexpected soldier on {tick}")
        require(tick not in entries, f"Multiple soldier attacks on {tick}")
        entries[tick] = ((0, 3)[slot], rank, action, entry)
    return entries


def verify(directory, expected, strict, soldiers=False):
    log = (directory / 'game.log').read_text(errors='replace')
    picks = [tuple(map(int, m)) for m in re.findall(
        r'\[tf-select\] fighter=(\d+) stage=(\d+) boss=(\d+) costume=(\d+)', log)]
    entries = soldier_entries(log) if soldiers else {}
    selections = []
    stats = []
    # Independent expected values taken from the US overlay.
    names = ['Backstreets', 'Badlands', 'Darkness', 'Mishima Fortress', 'Underground']
    hp = [130, 150, 170, 250, 250]
    events = [82, 101, 22, 39, 0]
    gates = [{3, 33, 36, 39, 42, 45, 59, 62, 65, 68, 71, 79},
             {6, 9, 12, 15, 18, 23, 26, 78, 81, 84, 86, 88, 90, 94, 97, 99},
             {6, 9, 12, 19}, {3, 9, 12, 19, 22, 24, 29, 32, 37}, set()]
    frames, score = 3600, 0
    for chapter, group in groupby(read_trace(directory/'gameplay.jsonl'), lambda r: r['chapter']):
        require(chapter == len(stats), 'Unexpected arena order or replay')
        if chapter == expected:
            break
        name = names[chapter]
        start_score = score
        ticks = list(group)
        entry, end = ticks[0], ticks[-1]
        require(entry['arena'] == (11, 5, 17, 15, 16)[chapter], f'{name} arena')
        require(entry['hp'] == 130, f'{name} initial HP')
        require(entry['frames'] == (3600 if chapter == 4 else frames), f'{name} clock carry')
        require(entry['score'] == score, f'{name} score carry')
        require(picks[chapter][0] == picks[0][0] and picks[chapter][1] == chapter+1, 'Selection changed')
        if picks[0][0] == 42:
            require(picks[chapter][2] == (22, 14, 6, 13, 56)[chapter], f'{name} Jun route')
        previous = None
        seen = set()
        peaks = heals = misses = 0
        fallen = {}
        if strict and 'chainLimit' in entry['enemies'][0]:
            if chapter == 3:
                require(entry['scroll'] == 680 and entry['wait'] == 4, 'Fortress entrance')
            if chapter == 4:
                require(entry['boss'] and abs(entry['along'] + 1000) < 5, 'Underground entrance')
        for r in ticks:
            require(0 <= r['frames'] <= 5940 and r['hp'] <= 130, f'{name} clock/HP bounds')
            require(score <= r['score'] <= 99999990, f'{name} score regressed')
            score = r['score']
            if r['wait']:
                seen.add(r['event'])
            live = [i for i,e in enumerate(r['enemies']) if e['live'] and e['hp']]
            peaks = max(peaks,len(live))
            allowed = {1} if r['boss'] else {0,3}
            require(set(live) <= allowed, f'{name} slot mix at tick {r["tick"]}')
            require(r['phase'] != 3, f'{name} defeat')
            if strict and 'pitch' in r:
                # SLUS 800B5020 changes the pitch target one degree at a time,
                # interpolating by 1/8 with signed truncation and a floor limit.
                old = previous['pitch'] if previous else 10922
                goal = r['pitchGoal']
                if previous and r['phase'] in (0, 1):
                    require(goal in (previous['pitchGoal'], old-728, old+728),
                            f"{name} pitch target jumped on {r['tick']}")
                    expected_pitch = max(10922, min(65536, old+int((goal-old)/8)))
                    require(r['pitch'] == expected_pitch, f"{name} pitch mismatch on {r['tick']}")
                require(10922 <= r['pitch'] <= 65536, f'{name} pitch out of bounds')
                for i, enemy in enumerate(r['enemies']):
                    if 'chainLimit' not in enemy:
                        continue
                    if enemy['strike'] or enemy['sent']:
                        require(i in live and r['owner'] == i, f"{name} unowned strike on {r['tick']}")
                        require(0 < enemy['chain'] <= enemy['chainLimit'],
                                f"{name} string length on {r['tick']}")
                        require(enemy['decision'] and enemy['partnerDelay'] < 0,
                                f"{name} held CPU input on {r['tick']}")
                    # A hidden body may still reserve its slot. Count from
                    # the first KO sample, including an immediate respawn.
                    if i in fallen:
                        generation, tick = fallen[i]
                        if generation != enemy['gen'] or r['phase'] == 2:
                            require(r['tick'] - tick >= 104, f"{name} early slot reuse on {r['tick']}")
                            del fallen[i]
                    if previous and previous['enemies'][i]['live'] and not enemy['hp']:
                        fallen[i] = (enemy['gen'], r['tick'])
                for i in live:
                    enemy = r['enemies'][i]
                    require(0 <= enemy['cpuDelay'] <= 250, f'{name} CPU delay out of bounds')
                    require(not (enemy['strike'] and enemy['partnerDelay'] >= 0),
                            f"{name} struck during partner delay on {r['tick']}")
            if soldiers and not r['boss']:
                issued = [i for i, enemy in enumerate(r['enemies']) if enemy['strike']]
                record = entries.get(r['tick'])
                require(bool(issued) == bool(record), f"Missing soldier decision or strike on {r['tick']}")
                if record:
                    slot, rank, action, move = record
                    enemy = r['enemies'][slot]
                    require(move > 0, f"Native fallback for {action} on {r['tick']}")
                    require(issued == [slot] and r['owner'] == slot and enemy['rank'] == rank and
                            enemy['classicAttack'] == action, f"Wrong soldier strike on {r['tick']}")
                    selections.append((slot, action))
            misses += not r['playerInFrame']
            if previous:
                require(r['event'] >= previous['event'], f'{name} script cursor went back')
                if not r['boss'] and chapter < 4:
                    require(r['scroll'] >= previous['scroll'], f'{name} camera reversed')
                    if r['wait'] and previous['event'] == r['event'] and previous['wait']:
                        require(r['scroll'] == previous['scroll'], f'{name} lock moved')
                if r['hp'] > previous['hp']:
                    require(r['hp'] == min(130,previous['hp']+50), f'{name} unexpected healing')
                    heals += 1
            previous = r
        if strict:
            require(not misses, f'{name} player outside the view on {misses} ticks')
            require(end['tick']-entry['tick']+1 == len(ticks), f'{name} missing ticks')
        require(end['phase'] == 2, f'{name} did not reach clear')
        require(end['event'] == events[chapter], f'{name} did not finish script')
        require(peaks == (1 if chapter == 4 else 2), f'{name} fighter count')
        require(gates[chapter] <= seen, f'{name} missing waits {gates[chapter]-seen}')
        boss = next(r for r in ticks if r['boss'])
        require(boss['enemies'][1]['hp'] == hp[chapter], f'{name} boss HP')
        clear = next(r for r in ticks if r['phase']==2)
        if strict:
            require(end['tick'] >= clear['tick']+120, f'{name} incomplete results')
            target = (2400,3000,3600,0,0)[chapter]
            # Clock freezes once the boss is down.
            elapsed = boss['frames'] - clear['frames']
            require(end['frames'] == min(5940, clear['frames'] + max(0,target-elapsed)), f'{name} time bonus')
        if chapter < expected-1:
            require(end['ready'] and end['tick'] >= clear['tick']+120, f'{name} premature transfer')
        if end['tick'] >= clear['tick']+60:
            require(score == clear['score'] + [5000,10000,15000,20000,0][chapter] + clear['hp']*100,
                    f'{name} result awards')
        frames = end['frames']
        stats.append((name, end['arena'], picks[chapter][2], hp[chapter], len(ticks), start_score,
                      score, clear['hp'], heals, misses))
        print(f'{name} | {end["arena"]} | {picks[chapter][2]} | {hp[chapter]} | {len(ticks)} | '
              f'{start_score} | {score} | {clear["hp"]} | {heals} | {misses}')
    require(len(stats) == expected, f'Expected {expected} clears, found {len(stats)}')
    if soldiers:
        require(selections, "No direct soldier attacks observed")
        for slot in (0, 3):
            actions = [action for index, action in selections if index == slot]
            print(f"Slot {slot} selected {len(actions)} native strikes. Actions {sorted(set(actions))}")
    if expected == 4 and strict:
        require('[classic] progress=1 saved=1' in log, 'First key not recorded')
        require('Progress=1' in (directory/'tekken-force.ini').read_text(), 'First key did not persist')
    if expected == 5:
        require('[classic] progress=4 saved=1' in log, 'Doctor flag missing from log')
        require('Progress=4' in (directory/'tekken-force.ini').read_text(), 'Doctor flag did not persist')

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directory', type=Path)
    parser.add_argument('--clears', type=int, choices=range(1,6), default=4)
    parser.add_argument('--strict', action='store_true',
                        help='Require continuous trace, framing, full result tally, time carry and key checks')
    parser.add_argument('--soldiers', action='store_true',
                        help='Require direct TU3 soldier entries to agree with every logged strike')
    args = parser.parse_args()
    print('Stage | Arena | Boss ID | Boss HP | Ticks | Starting score | Last score | Life | Heals | Outside view')
    try:
        verify(args.directory, args.clears, args.strict, args.soldiers)
    except (ValueError, OSError, IndexError, StopIteration) as exc:
        sys.exit('FAIL ' + str(exc))
    print('PASS', args.clears, 'live stage clears')
