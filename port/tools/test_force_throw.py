"""Check the live throw verifier with synthetic controller, damage and pose data."""
from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
import runpy
import sys
import unittest
from unittest.mock import patch


qa = Path(__file__).resolve().parents[2] / 'QA'
with patch.object(sys, 'path', [str(qa), *sys.path]):
    check_throw = runpy.run_path(str(qa / 'VerifyThrow.py'))['check_throw']


class TimedThrow(unittest.TestCase):
    def setUp(self):
        self.log = (
            '[input] inject X+A at +0ms hold 105\n'
            '[classic-hit] tick=4 fromPlayer=1 raw=0 flags=80020000 classic=0 points=0 move=Thrmv_test\n'
            '[classic-timed] tick=97 amount=35 points=700\n'
        )
        self.rows = {}
        for t in range(130):
            paired = 4 < t <= 97
            frame = t-4 if paired else 1
            enemy = dict(id=7, gen=2, live=t < 97, hp=15 if t < 97 else 0, frame=frame,
                         posture=12 if paired else 3, move=1112 if paired else 22)
            self.rows[t] = dict(phase=0, link=7, score=0 if t < 97 else 700,
                                enemies=[enemy], frame=frame, posture=1, move=1000 if paired else 9)

    def result(self):
        with redirect_stdout(StringIO()) as output:
            check_throw(self.log, self.rows)
        return output.getvalue()

    def test_upright_thrower_and_overkill(self):
        self.assertIn('X+A | 97 | 0 | 93 | 35 | 15 | 0 | 700', self.result())

    def test_unconfirmed_attempts(self):
        for original, replacement in [('X+A', 'A'), ('Thrmv_test', 'jab'),
                                      ('80020000', '80000000'), ('fromPlayer=1', 'fromPlayer=0')]:
            with self.subTest(original=original), self.assertRaisesRegex(ValueError, 'confirmed throw'):
                check_throw(self.log.replace(original, replacement), self.rows)

    def test_interrupted_or_unrelated_pair(self):
        row = self.rows[50]
        enemy = row['enemies'][0]
        for actor, field in [(row, 'link'), (row, 'move'), (row, 'frame'), (row, 'posture'),
                             (enemy, 'move'), (enemy, 'frame'), (enemy, 'posture'), (enemy, 'gen')]:
            with self.subTest(field=field), patch.dict(actor, {field: 0}):
                with self.assertRaisesRegex(ValueError, 'Broken paired'):
                    self.result()

    def test_incorrect_damage_or_points(self):
        enemy = self.rows[97]['enemies'][0]
        with patch.dict(enemy, hp=1), self.assertRaisesRegex(ValueError, 'Wrong HP'):
            self.result()
        with self.assertRaisesRegex(ValueError, 'Incorrect logged award'):
            check_throw(self.log.replace('points=700', 'points=300'), self.rows)
        # A second credit from the HP-loss fallback on the following tick.
        self.rows[98]['score'] += 150
        with self.assertRaisesRegex(ValueError, 'Score rose'):
            self.result()


if __name__ == '__main__':
    unittest.main()
