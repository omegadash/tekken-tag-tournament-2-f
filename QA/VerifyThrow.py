"""Validate a live throw, its timed HP loss and the resulting Force score."""
import argparse
from collections import Counter
from pathlib import Path
import re
import sys

from Verify import combat_award, read_trace, require


def recorded_awards(log):
    """Recompute awards from raw quantities before the victim's life clamps."""
    scores, direct, timed = Counter(), Counter(), Counter()
    commands = {}
    buttons = grab = None
    for line in log.splitlines():
        press = re.match(r'^\[input\] inject (X\+A|Y\+B) ', line)
        if press:
            buttons = press[1]
            grab = None
        if not line.startswith(('[classic-timed] ', '[classic-hit] ')):
            continue
        event = dict(re.findall(r'(\w+)=(\S+)', line))
        t = int(event['tick'])
        expected = combat_award(event)
        if line.startswith('[classic-timed] '):
            amount = int(event['amount'])
            if expected:
                require(grab is not None and 3 <= t - grab <= 180,
                        f'Timed damage without a confirmed throw at {t}')
                timed[t] += amount
                commands[t] = buttons, grab
        else:
            power = int(event['raw'])
            player = int(event['fromPlayer'])
            direct[t] += max(0, int(event['classic'])) * player
            if (buttons and player and not power and not int(event['classic']) and
                    int(event['flags'], 16) & 0x20000 and event['move'].startswith('Thrmv')):
                grab = t
        scores[t] += expected
    require(timed, 'No positive timed throw credit')
    return scores, direct, timed, commands


def check_throw(log, rows):
    scores, direct, timed, commands = recorded_awards(log)
    require(rows, 'Missing trace')
    # The automatic score fallback must not pay the same HP loss twice.
    score = 0
    for t, r in rows.items():
        if r['phase'] in (0, 1):
            require(r['score'] - score == scores[t],
                    f"Score rose by {r['score'] - score} on {t}, expected {scores[t]}")
        score = r['score']
    print('Input | Tick | Slot | Paired ticks | Timed damage | HP before | HP after | Timed points')
    for t, total in timed.items():
        before, after = rows[t-1], rows[t]
        require(after['phase'] in (0, 1), f'Timed event outside a fight at {t}')
        victims = [(i, a, b) for i, (a, b) in enumerate(zip(before['enemies'], after['enemies']))
                   if a['live'] and a['id'] == b['id'] and a['gen'] == b['gen'] and b['hp'] < a['hp']]
        require(len(victims) == 1, f'Expected one identifiable victim at {t}')
        slot, a, b = victims[0]
        require(b['hp'] == max(0, a['hp'] - total - direct[t]), f'Wrong HP loss at {t}')
        buttons, grab = commands[t]
        # Jun stays upright (1) while the victim enters posture 12.
        # TU3 starts adjacent 112-byte throw records on the following
        # tick. Require the actual synchronized pair through the damage,
        # even if the KO has already retired the targeting marker.
        moves = rows[grab + 1]['move']
        for j in range(grab + 1, t + 1):
            row = rows[j]
            target = row['enemies'][slot]
            require(target['id'] == a['id'] == row['link'] and target['gen'] == a['gen'] and
                    row['posture'] in (1, 12) and target['posture'] == 12 and
                    row['frame'] == target['frame'] == j - grab and
                    moves and row['move'] == moves and target['move'] == moves + 112,
                    f'Broken paired throw animation at {j} leading to {t}')
        print(f"{buttons} | {t} | {slot} | {t-grab} | {total} | {a['hp']} | {b['hp']} | {20*total}")
    require(max(rows) >= max(timed) + 30, 'Missing post-throw score observations')
    print(f'PASS {len(timed)} timed damage ticks, {20*sum(timed.values())} timed points')


def verify(folder):
    log = (folder / 'game.log').read_text(errors='replace')
    rows = {row['tick']: row for row in read_trace(folder / 'gameplay.jsonl')}
    check_throw(log, rows)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('folder', type=Path)
    try:
        verify(parser.parse_args().folder)
    except (OSError, KeyError, IndexError, ValueError) as exc:
        sys.exit(f'FAIL {exc}')
