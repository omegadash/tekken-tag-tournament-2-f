"""Check live host traces against the supplied US Force tables. No game writes."""
import argparse
import configparser
from collections import Counter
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
    for match in re.finditer(r"\[classic-soldier\] tick=(\d+) slot=(\d+) (?:model|palette)=(\d+) "
                             r"rank=(\d+) action=(\d+) entry=(\d+)(?=\s|\[|$)", log):
        tick, slot, model, rank, action, entry = map(int, match.groups())
        require(slot in (0, 1) and model in (98, 99), f"Unexpected soldier on {tick}")
        require(tick not in entries, f"Multiple soldier attacks on {tick}")
        entries[tick] = ((0, 3)[slot], rank, action, entry)
    return entries


def events(log, tag):
    """A complete gameplay record may share a line with another thread."""
    for match in re.finditer(rf'\[{re.escape(tag)}\] ([^\r\n\[]+)', log):
        yield dict(re.findall(r'(\w+)=(\S+)', match[1]))


def combat_award(event):
    if 'amount' in event:
        amount = int(event['amount'])
        expected = 20 * amount if 0 < amount <= 0x7fff else 0
    else:
        power = int(event['raw'])
        expected = 10 * power * int(event['fromPlayer']) if 0 < power <= 0x3fff else 0
    require(int(event['points']) == expected, f"Incorrect logged award at {event['tick']}")
    return expected


def combat_awards(log):
    awards = Counter()
    for event in events(log, 'classic-friendly'):
        require(int(event['fromPlayer']) == 0 and int(event['points']) == 0,
                f"Friendly hit credited to player at {event['tick']}")
    for tag in ('classic-hit', 'classic-timed'):
        for event in events(log, tag):
            awards[int(event['tick'])] += combat_award(event)
    return awards


def check_start(row, slot, previous):
    """No new attack on wake. A missed continuation needs a real prior clip."""
    actor = row['enemies'][slot]
    tick = row['tick']
    if not actor.get('followThrough'):
        require(not row.get('wakeProtected'), f'Fresh attack during wake protection at {tick}')
        return
    require(previous is not None and not row['boss'] and (row['down'] or row['wakeProtected']),
            f'Follow-through without a fall at {tick}')
    start, previous_slot, last = previous
    require(slot == previous_slot and actor['gen'] == last['gen'] and
            actor['chain'] == last['chain'] + 1, f'Changed attacker on fall at {tick}')
    key = last['classicAttack'], last['chain'], bool(last.get('followThrough')), actor['classicAttack']
    allowed = {(305, 1, False, 300): 43}
    if slot == 3:
        allowed.update({(300, 2, False, 295): 44, (295, 3, True, 300): 26})
    require(key in allowed and tick - start >= allowed[key], f'Invalid fall link at {tick}')


def saved_progress(path):
    profile = configparser.ConfigParser(interpolation=None)
    profile.read_string(path.read_text(encoding='utf-8-sig'))
    return profile.getint('Classic', 'Progress')


def attempts(trace):
    """Back+A resets the current arena without going through character select."""
    for chapter, group in groupby(trace, lambda r: r['chapter']):
        ticks = []
        for row in group:
            if ticks and ticks[-1]['phase'] == 3 and row['phase'] != 3:
                yield chapter, ticks
                ticks = []
            ticks.append(row)
        yield chapter, ticks


def run_events(log):
    """Associate saves with the attempt that issued them, including failures."""
    starts, saves = [], []
    # Renderer stack diagnostics can share a line with a complete
    # gameplay tag. Match the tag and complete fields even in that case.
    for match in re.finditer(
            r'\[tf-run\] arena=(\d+) player=(\d+) score=(\d+) life=(\d+)/(\d+)(?=\s|\[|$)'
            r'|\[classic\] progress=(\d+) saved=(\d+)(?=\s|\[|$)', log):
        if match[1] is not None:
            starts.append(tuple(map(int, match.groups()[:5])))
        else:
            saves.append((len(starts), int(match[6]), int(match[7])))
    return starts, saves


def record_framing(stats, row, live):
    """Count projected pairs and flag close foreground alignments for visual review."""
    if row['phase'] != 0 or not row['hp']:
        return
    for slot in live:
        enemy = row['enemies'][slot]
        if 'inFrame' not in enemy:
            continue
        together = bool(row['playerInFrame'] and enemy['inFrame'])
        if slot == row.get('target') and enemy.get('gen') == row.get('generation'):
            stats['locks'] += 1
            stats['locked_in'] += together
        if enemy.get('strike') or enemy.get('sent'):
            stats['starts'] += 1
            stats['start_in'] += together
            if not together:
                stats.setdefault('first_miss', row['tick'])
        # Enemy offsets are relative to P1. Positive depth is toward the
        # camera. One body-contact distance along the stage is a review
        # threshold only. Projected torsos do not prove mesh visibility.
        if together and 'along' in enemy and 'depth' in enemy:
            stats['pairs'] += 1
            if enemy['depth'] > 0 and abs(enemy['along']) < 420:
                stats['aligned'] += 1
                stats.setdefault('first_alignment', row['tick'])


def verify(directory, expected, strict, soldiers=False, initial_progress=None, allow_retries=False,
           legacy_underground=False):
    if initial_progress is not None:
        require(initial_progress in range(4), 'Invalid initial progress')
        require(expected == (5 if initial_progress == 3 else 4), 'Key count does not match route')
        require(saved_progress(directory / 'entry.ini') == initial_progress, 'Wrong starting keys')
    log = (directory / 'game.log').read_text(errors='replace')
    picks = [tuple(map(int, m)) for m in re.findall(
        r'\[tf-select\] fighter=(\d+) stage=(\d+) boss=(\d+) costume=(\d+)', log)]
    entries = soldier_entries(log) if soldiers else {}
    starts, saves = run_events(log)
    incoming = {int(e['tick']) for e in events(log, 'classic-hit')
                if e['fromPlayer'] == '0'} if strict and soldiers else set()
    awards = combat_awards(log) if strict and initial_progress is not None else None
    audit_run = initial_progress is not None or allow_retries
    retries = failed_misses = failed_outside = 0
    retry_entry = None
    selections = []
    framing = Counter()
    stats = []
    # Independent expected values taken from the US overlay.
    names = ['Backstreets', 'Badlands', 'Darkness', 'Mishima Fortress', 'Underground']
    hp = [130, 150, 170, 250, 250]
    final_events = [82, 101, 22, 39, 0]
    gates = [{3, 33, 36, 39, 42, 45, 59, 62, 65, 68, 71, 79},
             {6, 9, 12, 15, 18, 23, 26, 78, 81, 84, 86, 88, 90, 94, 97, 99},
             {6, 9, 12, 19}, {3, 9, 12, 19, 22, 24, 29, 32, 37}, set()]
    frames, score = 3600, 0
    for chapter, ticks in attempts(read_trace(directory/'gameplay.jsonl')):
        require(chapter == len(stats), 'Unexpected arena order or replay')
        if chapter == expected:
            require(initial_progress is None, 'Extra stage after final reward')
            break
        name = names[chapter]
        start_score = score
        entry, end = ticks[0], ticks[-1]
        failed = end['phase'] == 3
        attempt = chapter + retries
        require(chapter < len(picks), f'{name} missing selection')
        if audit_run:
            require(attempt < len(starts) and
                    starts[attempt] == (entry['arena'], picks[0][0], start_score, 130, 130),
                    f'{name} missing or inconsistent native stage start')
        if retry_entry is not None:
            require(all(entry[key] == retry_entry[key] for key in
                        ('chapter', 'arena', 'phase', 'event', 'scroll', 'wait', 'boss')),
                    f'{name} retry did not restart the stage')
            require(entry['tick'] > last_defeat, f'{name} retry tick regressed')
            retry_entry = None
        arena = (11, 5, 17, 15, 17)[chapter]
        if legacy_underground and chapter == 4 and entry['arena'] == 16:
            print('Archived Heavenly Garden capture. Fighter visibility was unreliable in this arena.')
        else:
            require(entry['arena'] == arena, f'{name} arena')
        require(entry['hp'] == 130, f'{name} initial HP')
        require(entry['frames'] == (3600 if chapter == 4 else frames), f'{name} clock carry')
        require(entry['score'] == score, f'{name} score carry')
        require(picks[chapter][0] == picks[0][0] and picks[chapter][1] == chapter+1, 'Selection changed')
        if chapter == 4:
            require(picks[chapter][2] == 56, 'Underground opponent is not the Doctor')
        if picks[0][0] == 42:
            require(picks[chapter][2] == (22, 14, 6, 13, 56)[chapter], f'{name} Jun route')
        previous = None
        seen = set()
        peaks = heals = misses = outside = 0
        fallen = {}
        last_start = None
        if strict and 'chainLimit' in entry['enemies'][0]:
            if chapter == 3:
                require(entry['scroll'] == 680 and entry['wait'] == 4, 'Fortress entrance')
            if chapter == 4:
                require(entry['boss'] and abs(entry['along'] + 1000) < 5, 'Underground entrance')
        for r in ticks:
            require(0 <= r['frames'] <= 5940 and 0 <= r['hp'] <= 130, f'{name} clock/HP bounds')
            require(score <= r['score'] <= 99999990, f'{name} score regressed')
            if awards is not None and r['phase'] in (0, 1):
                require(r['score'] == min(99999990, score + awards[r['tick']]),
                        f"{name} combat award mismatch at {r['tick']}")
            score = r['score']
            if r['wait']:
                seen.add(r['event'])
            live = [i for i,e in enumerate(r['enemies']) if e['live'] and e['hp']]
            record_framing(framing, r, live)
            peaks = max(peaks,len(live))
            allowed = {1} if r['boss'] else {0,3}
            require(set(live) <= allowed, f'{name} slot mix at tick {r["tick"]}')
            if r['phase'] == 3:
                require(allow_retries and failed, f'{name} defeat')
                require(not r['hp'] or not r['frames'], f'{name} loss without KO or timeout')
            if failed:
                require(r['phase'] != 2 and not r['ready'], f'{name} retry after clear')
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
                if r.get('wakeProtected') and soldiers:
                    require(r['tick'] not in incoming, f"{name} incoming contact on wake at {r['tick']}")
                for i, enemy in enumerate(r['enemies']):
                    if 'chainLimit' not in enemy:
                        continue
                    if enemy['strike'] or enemy['sent']:
                        check_start(r, i, last_start)
                        last_start = r['tick'], i, enemy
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
            # Defeated bodies are never solid. Preserve every raw miss and
            # separately require a projected torso throughout the KO animation.
            if failed:
                outside += not (r['playerInFrame'] if r['hp'] else r.get('playerTorsoProjected', False))
            if previous:
                if strict:
                    require(r['tick'] == previous['tick']+1, f'{name} missing ticks')
                require(r['event'] >= previous['event'], f'{name} script cursor went back')
                if not r['boss'] and chapter < 4:
                    require(r['scroll'] >= previous['scroll'], f'{name} camera reversed')
                    if r['wait'] and previous['event'] == r['event'] and previous['wait']:
                        require(r['scroll'] == previous['scroll'], f'{name} lock moved')
                if r['hp'] > previous['hp']:
                    require(r['hp'] == min(130,previous['hp']+50), f'{name} unexpected healing')
                    heals += 1
            previous = r
        if failed:
            retries += 1
            failed_misses += misses
            failed_outside += outside
            print(f'{name} defeat at tick {end["tick"]} | {len(ticks)} ticks | '
                  f'{misses} raw framing misses | {outside} outside view')
            require(not any(n == attempt+1 for n, _, _ in saves), f'{name} reward on defeat')
            if strict:
                require(not outside, f'{name} player outside the view on {outside} failed-attempt ticks')
            retry_entry, last_defeat = entry, end['tick']
            score = start_score
            continue
        if strict:
            require(not misses, f'{name} player outside the view on {misses} ticks')
        require(end['phase'] == 2, f'{name} did not reach clear')
        require(end['event'] == final_events[chapter], f'{name} did not finish script')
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
    if framing:
        print(f"Torso projection during fights | Player and lock {framing['locked_in']}/{framing['locks']} ticks "
              f"| Player and attacker {framing['start_in']}/{framing['starts']} starts "
              f"| First missed start {framing.get('first_miss', '-')}")
        if framing['pairs']:
            print(f"Visual review only | Enemy in foreground with along gap <420 on "
                  f"{framing['aligned']}/{framing['pairs']} projected pair ticks "
                  f"| First tick {framing.get('first_alignment', '-')} | Occlusion unknown")
    if soldiers:
        require(selections, "No direct soldier attacks observed")
        for slot in (0, 3):
            actions = [action for index, action in selections if index == slot]
            print(f"Slot {slot} selected {len(actions)} native strikes. Actions {sorted(set(actions))}")
    if allow_retries:
        print(f'Retries {retries} | Failed attempts had {failed_misses} raw framing misses '
              f'and {failed_outside} outside view')
    if expected == 5 or (expected == 4 and (strict or initial_progress is not None)):
        reward = 4 if expected == 5 else (initial_progress or 0)+1
        if audit_run:
            require(len(starts) == expected+retries, 'Unexpected stage start count')
            require(saves == [(len(starts), reward, 1)], 'Expected one successful reward on the final clear')
        else:
            require(any((value, ok) == (reward, 1) for _, value, ok in saves), 'Missing campaign reward')
        require(saved_progress(directory/'tekken-force.ini') == reward, 'Campaign reward did not persist')

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directory', type=Path)
    parser.add_argument('--clears', type=int, choices=range(1,6), default=4)
    parser.add_argument('--strict', action='store_true',
                        help='Require continuous trace, framing, full result tally, time carry and key checks')
    parser.add_argument('--soldiers', action='store_true',
                        help='Require direct TU3 soldier entries to agree with every logged strike')
    parser.add_argument('--initial-progress', type=int, choices=range(4),
                        help='Check entry.ini, route, one reward on final clear and committed progress')
    parser.add_argument('--allow-retries', action='store_true',
                        help='Accept same-stage retries after a KO or timeout and check their resets')
    parser.add_argument('--legacy-underground', action='store_true',
                        help='Accept archived Doctor runs in arena 16')
    args = parser.parse_args()
    print('Stage | Arena | Boss ID | Boss HP | Ticks | Starting score | Last score | Life | Heals | Outside view')
    try:
        verify(args.directory, args.clears, args.strict, args.soldiers,
               args.initial_progress, args.allow_retries, args.legacy_underground)
    except (ValueError, OSError, IndexError, KeyError, StopIteration, configparser.Error) as exc:
        sys.exit('FAIL ' + str(exc))
    print('PASS', args.clears, 'live stage clears')
