"""Synthetic QA traces for key carry, Doctor unlock and native stage retries."""
import json
import runpy
import unittest
from collections import Counter
from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
from tempfile import TemporaryDirectory


checks = runpy.run_path(str(Path(__file__).resolve().parents[2] / 'QA' / 'Verify.py'))
verify = checks['verify']


class CameraReview(unittest.TestCase):
    def setUp(self):
        self.stats = Counter()
        self.enemy = dict(inFrame=1, along=-419, depth=1, gen=7, sent=1, strike=1)
        self.row = dict(tick=24, phase=0, hp=1, playerInFrame=1, target=0,
                        generation=7, enemies=[self.enemy])

    def record(self, **changes):
        checks['record_framing'](self.stats, dict(self.row, **changes), [0])

    def test_start_is_counted_once_and_matches_active_lock(self):
        self.record()
        self.assertEqual(self.stats, dict(starts=1, start_in=1, pairs=1, aligned=1,
                                         first_alignment=24, locks=1, locked_in=1))
        self.record(generation=8, playerInFrame=0, tick=25)
        self.assertEqual(self.stats['locks'], 1)
        self.assertEqual(self.stats['starts'], 2)
        self.assertEqual(self.stats['start_in'], 1)
        self.assertEqual(self.stats['first_miss'], 25)

    def test_review_requires_a_live_projected_foreground_enemy(self):
        self.record(hp=0)
        self.record(phase=2)
        self.assertFalse(self.stats)
        for along, depth in ((0, -1), (0, 0), (420, 1), (-420, 1)):
            self.enemy.update(along=along, depth=depth)
            self.record()
        self.assertEqual(self.stats['pairs'], 4)
        self.assertEqual(self.stats['aligned'], 0)


class CampaignProgress(unittest.TestCase):
    def setUp(self):
        tmp = TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.folder = Path(tmp.name)

    def profile(self, file, value):
        (self.folder / file).write_text(f'[Classic]\nProgress={value}\n')

    def campaign(self, initial=0, losses=()):
        self.initial = initial
        self.stages = 5 if initial == 3 else 4
        self.profile('entry.ini', initial)
        self.profile('tekken-force.ini', initial+1)
        self.log, self.trace, self.retries = [], [], []
        gates = [(3, 33, 36, 39, 42, 45, 59, 62, 65, 68, 71, 79),
                 (6, 9, 12, 15, 18, 23, 26, 78, 81, 84, 86, 88, 90, 94, 97, 99),
                 (6, 9, 12, 19), (3, 9, 12, 19, 22, 24, 29, 32, 37), ()]
        score, clock = 0, 3600
        for chapter in range(self.stages):
            arena = (11, 5, 17, 15, 17)[chapter]
            boss = (22, 14, 6, 13, 56)[chapter]
            final_event = (82, 101, 22, 39, 0)[chapter]
            self.log.append(f'[tf-select] fighter=42 stage={chapter+1} boss={boss} costume=1')
            start = f'[tf-run] arena={arena} player=42 score={score} life=130/130'
            if chapter == 4:
                clock = 3600
            empty = {'live': 0, 'hp': 0}
            soldier = {'live': 1, 'hp': 15}
            pair = [soldier, empty, empty, soldier]
            duel = [empty, {'live': 1, 'hp': (130, 150, 170, 250, 250)[chapter]}, empty, empty]

            def tick(**changes):
                row = dict(tick=len(self.trace)+100, chapter=chapter, arena=arena,
                           hp=130, frames=clock, score=score, phase=0, scroll=0,
                           wait=0, event=0, boss=chapter == 4, ready=0,
                           enemies=duel if chapter == 4 else pair, playerInFrame=1,
                           playerTorsoProjected=1)
                row.update(changes)
                self.trace.append(row)

            for stage, kind in losses:
                if stage != chapter:
                    continue
                self.log.append(start)
                tick()
                self.log.append(f'[stacks] noise[classic-hit] tick={len(self.trace)+100} '
                                'fromPlayer=1 raw=10 points=100')
                tick(score=score+100, hp=30, frames=clock-1)
                if kind == 'ko':
                    tick(phase=3, score=score+100, hp=0, playerInFrame=0)
                else:
                    tick(phase=3, score=score+100, hp=30, frames=0)
                self.retries.append(len(self.trace))
            self.log.append(start)
            tick()
            for event in gates[chapter]:
                tick(wait=1, event=event)
            tick(boss=True, event=final_event, enemies=duel)
            for elapsed in range(121):
                if elapsed == 30:
                    score += (5000, 10000, 15000, 20000, 0)[chapter]
                if elapsed == 60:
                    score += 13000
                if elapsed == 120:
                    clock = min(5940, clock+(2400, 3000, 3600, 0, 0)[chapter])
                tick(phase=2, event=final_event, boss=True, enemies=[empty]*4,
                     ready=elapsed == 120 and chapter < self.stages-1)
        self.log.append(f'[classic] progress={initial+1} saved=1')

    def check_run(self, allow=True, soldiers=False, legacy=False):
        (self.folder / 'game.log').write_text('\n'.join(self.log)+'\n')
        (self.folder / 'gameplay.jsonl').write_text(''.join(json.dumps(r)+'\n' for r in self.trace))
        output = StringIO()
        with redirect_stdout(output):
            verify(self.folder, self.stages, True, soldiers=soldiers,
                   initial_progress=self.initial, allow_retries=allow, legacy_underground=legacy)
        return output.getvalue()

    def test_interleaved_native_start_and_wake_protection(self):
        self.campaign()
        for row in self.trace:
            for actor in row['enemies']:
                actor['strike'] = 0
        first = self.trace[0]
        first['owner'] = 0
        first['enemies'] = list(first['enemies'])
        first['enemies'][0] = dict(first['enemies'][0], strike=1, rank=1, classicAttack=296)
        self.log.append('[stacks] noise[classic-soldier] tick=100 slot=0 model=98 rank=1 action=296 entry=1722')
        self.assertIn('Slot 0 selected 1 native', self.check_run(soldiers=True))
        first.update(wakeProtected=1, pitch=10922, pitchGoal=10922)
        first['enemies'][0].update(chainLimit=4, sent=0)
        self.log.append('[stacks] data[classic-hit] tick=100 fromPlayer=0 raw=14 points=0')
        with self.assertRaisesRegex(ValueError, 'incoming contact on wake'):
            self.check_run(soldiers=True)

    def test_wake_allows_only_same_actor_follow_through(self):
        check = checks['check_start']
        actor = dict(followThrough=1, classicAttack=295, chain=3, gen=8)
        last = dict(classicAttack=300, chain=2, gen=8)
        row = dict(tick=300, enemies=[{}, {}, {}, actor], boss=False, down=True, wakeProtected=True)
        check(row, 3, (256, 3, last))
        for start in (None, (257, 3, last), (256, 0, last), (256, 3, dict(last, gen=7)),
                      (256, 3, dict(last, classicAttack=296))):
            with self.assertRaises(ValueError):
                check(row, 3, start)
        actor['followThrough'] = 0
        with self.assertRaisesRegex(ValueError, 'Fresh attack'):
            check(row, 3, (256, 3, last))

    def test_falling_jab_and_running_kick_recovery(self):
        check = checks['check_start']
        actor = dict(followThrough=1, classicAttack=300, chain=2, gen=1)
        row = dict(tick=143, enemies=[actor, {}, {}, actor], boss=False, down=True, wakeProtected=True)
        check(row, 0, (100, 0, dict(classicAttack=305, chain=1, gen=1)))
        actor['chain'] = 4
        jab = dict(classicAttack=295, chain=3, gen=1, followThrough=1)
        check(row, 3, (117, 3, jab))
        with self.assertRaises(ValueError):
            check(row, 0, (117, 0, jab))

    def test_each_key_and_doctor(self):
        for progress in range(4):
            with self.subTest(progress=progress):
                self.campaign(progress)
                self.assertIn('Underground' if progress == 3 else 'Fortress', self.check_run(False))

    def test_archived_doctor_arena_requires_opt_in(self):
        self.campaign(3)
        for row in self.trace:
            if row['chapter'] == 4:
                row['arena'] = 16
        start = max(i for i, line in enumerate(self.log) if '[tf-run]' in line)
        self.log[start] = self.log[start].replace('arena=17 ', 'arena=16 ')
        with self.assertRaisesRegex(ValueError, 'Underground arena'):
            self.check_run()
        self.assertIn('Archived Heavenly Garden', self.check_run(legacy=True))

    def test_interleaved_diagnostics(self):
        self.campaign(0)
        self.log = ['[stacks] tid=8 0x1FF' + line if line.startswith(('[tf-run]', '[classic]'))
                    else line for line in self.log]
        self.assertIn('Fortress', self.check_run(False))
        self.log.append('[stacks] tid=12 0xAFF[classic] progress=1 saved=1')
        with self.assertRaisesRegex(ValueError, 'one successful reward'):
            self.check_run(False)

    def test_retry_score_checks_timed_and_direct_awards(self):
        self.campaign(0, [(2, 'ko')])
        tick = self.trace[self.retries[0]-2]['tick']
        self.log = [s.replace('raw=10 points=100', 'raw=6 points=60') for s in self.log]
        with self.assertRaisesRegex(ValueError, 'combat award mismatch'):
            self.check_run()
        self.log.append(f'[classic-timed] tick={tick} amount=2 points=40')
        self.assertIn('Retries 1', self.check_run())
        self.log[-1] = self.log[-1].replace('points=40', 'points=60')
        with self.assertRaisesRegex(ValueError, 'Incorrect logged award'):
            self.check_run()

    def test_start_and_finish_profiles(self):
        self.campaign(1)
        self.profile('entry.ini', 0)
        with self.assertRaisesRegex(ValueError, 'starting keys'):
            self.check_run()
        self.profile('entry.ini', 1)
        self.profile('tekken-force.ini', 20)
        with self.assertRaisesRegex(ValueError, 'persist'):
            self.check_run()

    def test_doctor_requires_three_keys(self):
        for initial, stages in [(0, 5), (2, 5), (3, 4)]:
            self.campaign(initial)
            self.stages = stages
            with self.assertRaisesRegex(ValueError, 'route'):
                self.check_run()
        self.campaign(3)
        self.log = [line.replace('=42 ', '=7 ').replace('boss=56', 'boss=13') for line in self.log]
        with self.assertRaisesRegex(ValueError, 'Doctor'):
            self.check_run()

    def test_repeated_defeats_and_doctor_reset(self):
        self.campaign(3, [(1, 'ko'), (1, 'timeout'), (4, 'ko')])
        self.assertIn('Retries 3 | Failed attempts had 2 raw framing misses and 0 outside view',
                      self.check_run())
        with self.assertRaisesRegex(ValueError, 'defeat'):
            self.check_run(False)

    def test_rejects_invalid_retry_or_missing_start(self):
        self.campaign(0, [(2, 'ko')])
        self.trace[self.retries[0]-1]['hp'] = 1
        with self.assertRaisesRegex(ValueError, 'without KO'):
            self.check_run()
        self.campaign(0, [(2, 'ko')])
        self.log.remove(next(line for line in self.log if line.startswith('[tf-run] arena=17 ')))
        with self.assertRaisesRegex(ValueError, 'native stage start'):
            self.check_run()

    def test_rejects_incomplete_reset(self):
        for key, value in [('hp', 30), ('score', 99999), ('frames', 12), ('event', 40)]:
            with self.subTest(key=key):
                self.campaign(2, [(3, 'ko')])
                self.trace[self.retries[0]][key] = value
                with self.assertRaises(ValueError):
                    self.check_run()

    def test_no_reward_on_failure_or_duplicate_save(self):
        self.campaign(1, [(3, 'ko')])
        self.log.insert(-1, self.log.pop())
        with self.assertRaisesRegex(ValueError, 'reward on defeat'):
            self.check_run()
        self.campaign(3)
        self.log.append(self.log[-1])
        with self.assertRaisesRegex(ValueError, 'one successful reward'):
            self.check_run()

    def test_strict_framing_on_both_attempts(self):
        for offset, key in [(-2, 'playerInFrame'), (-1, 'playerTorsoProjected'), (0, 'playerInFrame')]:
            with self.subTest(offset=offset):
                self.campaign(0, [(0, 'ko')])
                self.trace[self.retries[0]+offset][key] = 0
                with self.assertRaisesRegex(ValueError, 'outside the view'):
                    self.check_run()


if __name__ == '__main__':
    unittest.main()
