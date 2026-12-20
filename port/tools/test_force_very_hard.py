"""Regression tests for paired Very Hard replay coverage."""
import unittest

from check_force_very_hard import coverage, selection, check_arena


LOG = """[tf-select] boss=33 costume=1
[tf-run] arena=46 player=14 score=0 life=180/180
[tf-pace] level=3 approach=18.0
[tf-stage] wave=5 phase=2 active=0 spawn=0 ko=14 hp=131
[tf-select] boss=47 costume=2
[tf-run] arena=15 player=14 score=4600 life=161/180
[tf-pace] level=3 approach=18.0
[tf-stage] wave=5 phase=2 active=0 spawn=0 ko=14 hp=60
"""


class VeryHard(unittest.TestCase):
    def test_draws_and_clears(self):
        entries, bosses, clears = selection(LOG.splitlines())
        self.assertEqual([e[3] for e in entries], [180, 161])
        self.assertEqual(bosses, [33, 47])
        self.assertEqual(clears, [131, 60])

    def test_incomplete_or_changed_run(self):
        for bad in (LOG.replace("boss=47", "unknown"),
                    LOG.replace("hp=60", "unknown"),
                    LOG.replace("15 player=14", "15 player=19"),
                    LOG.replace("161/180", "161/190"),
                    LOG + "[tf-pace] level=2 approach=16.0"):
            with self.subTest(log=bad), self.assertRaises(ValueError):
                selection(bad.splitlines())

    def test_fighters_and_each_arena_must_vary(self):
        first = (14, [33, 47])
        coverage([first, (19, [30, 20])])
        for second in ((14, [30, 20]), (19, [33, 20]), (19, [30, 47])):
            with self.subTest(second=second), self.assertRaises(ValueError):
                coverage([first, second])

    def test_missing_or_wrong_opening(self):
        with self.assertRaisesRegex(ValueError, "missing arena clear"):
            check_arena([], 46)
        row = dict(wave=1, phase=0, score=0, hp=170)
        with self.assertRaisesRegex(ValueError, "opening"):
            check_arena([row], 46, start_life=180)


if __name__ == "__main__":
    unittest.main()
