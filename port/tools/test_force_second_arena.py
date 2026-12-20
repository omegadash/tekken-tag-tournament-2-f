"""Boundary checks for the second-arena acceptance replay."""
import unittest

from check_force_second_arena import arena_rows, attempts, pressure


def row(arena=15, wave=1, phase=0, hp=180, score=4600):
    return dict(arena=arena, wave=wave, phase=phase, hp=hp, score=score)


def transfer(hp):
    return [row(46, score=0), row(46, 5, 2, hp)]


class SecondArena(unittest.TestCase):
    def test_transfer_life_and_cap(self):
        for hp, expected in [(1, 31), (149, 179), (150, 180), (178, 180)]:
            start = row(hp=expected)
            self.assertEqual(list(arena_rows(transfer(hp) + [start])), [start])
        with self.assertRaisesRegex(ValueError, "transfer life"):
            list(arena_rows(transfer(75) + [row(hp=106)]))

    def test_cannot_start_mid_run(self):
        with self.assertRaisesRegex(ValueError, "Tulip clear"):
            list(arena_rows([row()]))
        with self.assertRaisesRegex(ValueError, "arena missing"):
            list(arena_rows(transfer(180)))

    def test_wave_one_retry_is_distinct(self):
        lost = row(phase=3, hp=0)
        rows = transfer(150) + [row(), lost, lost, row()]
        self.assertEqual([key for key, _ in attempts(arena_rows(rows))],
                         [(1, 1), (1, 1), (1, 1), (2, 1)])
        with self.assertRaisesRegex(ValueError, "retry"):
            list(arena_rows(rows[:-1] + [row(hp=90)]))

    def test_missing_protection_without_a_strike_still_fails(self):
        floor = dict(row(), tick=100, posture=12, wakeProtected=0,
                     enemies=[dict(live=False, autoRunAttack=0, strike=0, sent=0)])
        self.assertEqual(pressure([floor])["review"], [(100, "unprotected knockdown")])
        floor["wakeProtected"] = 1
        self.assertFalse(pressure([floor])["review"])

    def test_old_trace_cannot_pass_guard_checks(self):
        with self.assertRaisesRegex(ValueError, "telemetry"):
            pressure([row()])
        with self.assertRaisesRegex(ValueError, "telemetry"):
            pressure([dict(row(), wakeProtected=0, enemies=[{}])])


if __name__ == "__main__":
    unittest.main()
