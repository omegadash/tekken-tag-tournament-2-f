"""Check the selected TU3 clips against the actual guest animation and hit logs."""
import argparse
import sys
from pathlib import Path

from Verify import events, read_trace, require, soldier_entries


# Action -> native entry, first and last active frame, Force base power.
CLIPS = {
    305: (2037, 9, 9, 20),
    376: (2179, 11, 12, 16),
    3805: (2184, 15, 16, 21),
    373: (1647, 14, 15, 20),
    375: (2004, 16, 16, 28),
    364: (2116, 23, 25, 15),
}


def verify(folder):
    rows = {r['tick']: r for r in read_trace(folder / 'gameplay.jsonl')}
    log = (folder / 'game.log').read_text(errors='replace')
    entries = soldier_entries(log)
    probes = {int(e['tick']): e for e in events(log, 'tf-probe')}
    pressure = {int(e['tick']): e for e in events(log, 'tf-pressure')}
    contacts = [h for h in events(log, 'classic-hit') if h['fromPlayer'] == '0']
    queries = list(events(log, 'tf-capsule'))
    seen = set()
    previous = None
    hits = 0
    print('Action | Tick | Slot | Posture | Active | Last played frame | Link | Neutral | Queries | Contact')
    for tick, p in probes.items():
        action = int(p['action'])
        slot, rank, chosen, entry = entries[tick]
        r = rows[tick]
        actor = r['enemies'][slot]
        label = f'{action} at {tick}'
        require(r['chapter'] == 3 and not r['boss'] and r['owner'] == slot and
                actor['live'] and actor['strike'] and actor['rank'] == rank and
                slot == 3 * int(p['slot']) and chosen == actor['classicAttack'] == action and
                0 < actor['chain'] <= actor['chainLimit'] and actor['partnerDelay'] < 0 and
                not r['wakeProtected'], f'Illegal soldier start {label}')
        if action == 3805:
            require(previous is not None and previous[0:3] == (376, slot, actor['gen']) and
                    tick - previous[3] in (13, 14) and actor['command'] == 0 and
                    actor['chain'] == previous[4] + 1 and int(pressure[tick]['reload']) == 0,
                    f'Invalid RK redirect {label}')
        previous = action, slot, actor['gen'], tick, actor['chain']
        if action not in CLIPS or action in seen:
            continue
        expected, first, last, power = CLIPS[action]
        require((entry, int(p['first']), int(p['last'])) == (expected, first, last),
                f'Wrong live entry or active frames {label}')
        if action == 305:
            require(int(pressure[tick]['dash']) >= 6, f'No run into {label}')

        # Input is logged at t. The guest publishes the first pose at t+1.
        # The last pose of a linked clip shares a tick with the new input.
        end = tick + 1
        while end in rows:
            body = rows[end]['enemies'][slot]
            if body['move'] != int(p['move']) or body['gen'] != actor['gen']:
                break
            require(body['frame'] == end - tick, f'Skipped or repeated guest frame {label}')
            if body['frame'] <= first:
                require(rows[end]['owner'] == slot and body['classicAttack'] == action,
                        f"Lost attack ownership before contact {label}, frame {body['frame']}, "
                        f"posture {body['posture']}")
            end += 1
        played = end - tick - 1
        require(end in rows and played >= last, f'Incomplete active window {label}')
        link, neutral = int(p['link']), int(p['neutral'])
        require(neutral >= last and (not link or last < link <= neutral), f'Invalid recovery {label}')
        nxt = next((t for t in probes if t > tick and entries[t][0] == slot), None)
        if nxt is not None and nxt - tick < neutral:
            require(link and nxt - tick >= link and rows[nxt]['enemies'][slot]['chain'] > 1,
                    f'Early re-entry {label}')

        def in_clip(e):
            return int(e['action']) == action and tick < int(e['tick']) < end

        frames = [q for q in queries if in_clip(q)]
        require(frames, f'No collision queries for {label}')
        for q in frames:
            require(first <= int(q['frame']) == int(q['tick']) - tick <= last,
                    f'Query outside window {label}')
        details = []
        for h in filter(in_clip, contacts):
            frame = int(h['tick']) - tick
            require(first <= frame <= last and int(h['raw']) == power,
                    f'Unexpected contact timing or power {label}')
            guarded = int(h['flags'], 16) & 0x10000000
            kind = 'guard' if guarded else 'hit'
            details.append(f"{kind} frame {frame} damage {h['classic']}")
            hits += 1
        posture = rows[tick + first]['enemies'][slot]['posture']
        print(f'{action} | {tick} | {slot} | {posture} | {first}-{last} | {played} | {link} | {neutral} | '
              f'{len(frames)} | {", ".join(details) or "no contact"}')
        seen.add(action)
        if seen == CLIPS.keys():
            break
    require(seen == CLIPS.keys(), f'Missing clips {sorted(CLIPS.keys() - seen)}')
    require(hits, 'No live contacts in the fixture')
    print(f'PASS {len(seen)} soldier clips, {hits} contacts including guards')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('folder', type=Path)
    try:
        verify(parser.parse_args().folder)
    except (ValueError, OSError, KeyError, IndexError) as exc:
        sys.exit(f'FAIL {exc}')
