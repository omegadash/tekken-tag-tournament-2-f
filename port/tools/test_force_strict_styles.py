import unittest
from collections import defaultdict
from unittest.mock import patch

from check_force_overlap_campaigns import arena_attempts
from check_force_strict_styles import Coverage, style, windows


class StyleTests(unittest.TestCase):
    def test_retry_numbering(self):
        rows = [dict(arena=a, wave=1, phase=p) for a, p in
                [(46, 0), (46, 3), (46, 0), (15, 0), (15, 3), (15, 0)]]
        self.assertEqual([key[0] for key, _ in arena_attempts(rows)], [1, 1, 2, 1, 1, 2])

    def test_transcript(self):
        text = ["DEFEAT 1", "1.2 7 1 0 0 67 ('LEFT+B 110 245', 'A 110 280', 'Y 115 210')",
                "1.5 8 1 3 0 0 ('BACK+A 160 0',)", "2.2 9 1 0 0 67 ('RB 95 285',)"]
        self.assertEqual(windows(text), {7: (1, 67, "mixed"), 9: (1, 67, None)})
        self.assertEqual(style(["RIGHT", "A+B", "X"]), "double_kick")
        self.assertIsNone(style(["A+B"]))

    @staticmethod
    def row(tick):
        return dict(arena=46, wave=1, hp=67, tick=tick, move=23, enemies=[{"id": 5}])

    @patch("check_force_strict_styles.impacts", return_value=[{0: 4, 2: 4}])
    def test_damage_tick_boundaries(self, _):
        audit = Coverage({1: (1, 67, "mixed"), 90: (1, 67, "string"), 92: (1, 67, None)})
        audit.wave([self.row(t) for t in (1, 81, 82, 90, 91, 92, 93)], defaultdict(set), {})
        audit.wave([self.row(t) for t in (94, 95)], defaultdict(set), {})
        self.assertEqual(audit.damage[46], {"mixed": 1, "string": 1})
        self.assertEqual(audit.moves[46], {23})

    def test_boss_is_exempt(self):
        row = dict(self.row(3), wave=5)
        with self.assertRaisesRegex(ValueError, "solo boss"):
            Coverage({}).wave([row], {}, {(3, 5): [False]})

    def test_mismatched_hp(self):
        with self.assertRaisesRegex(ValueError, "pad trace mismatch"):
            Coverage({1: (1, 66, None)}).wave([self.row(1)], {}, {})

    def test_commands_alone_insufficient(self):
        audit = Coverage({1: (1, 67, "mixed")})
        audit.wave([self.row(1)], {}, {})
        with self.assertRaisesRegex(ValueError, "missing boss damage"):
            audit.check(29)
