import unittest
from collections import defaultdict

from check_force_strict_route import depth_steps, measure, side_contacts, single_owner


def row(t, z, dz):
    return dict(tick=t, motion="step", axes=[0, 1], accepted=[0, dz], root=[0, z],
                wave=5, owner=0, enemies=[dict(id=10, strike=0, sent=0)])


class RouteTests(unittest.TestCase):
    def test_limits_depth_to_actual_and_accepted_travel(self):
        rows = [row(1, 0, 20), row(2, 50, 20), row(3, 35, -20), row(4, 23, -20)]
        self.assertEqual(list(depth_steps(rows)), [(1, 1, 20), (3, -1, 12)])

    def test_no_credit_for_blocked_or_unrelated_motion(self):
        rows = [row(1, 0, 10), row(2, 0, 10), row(3, 50, 0), row(4, 80, 10),
                dict(row(5, 100, 10), motion="native")]
        self.assertEqual(list(depth_steps(rows)), [])

    def test_delayed_attack_must_match_owner(self):
        r = row(1, 0, 0)
        r["enemies"][0]["strike"] = 1
        single_owner(r)
        r["enemies"].append(dict(id=11, strike=0, sent=1))
        with self.assertRaisesRegex(ValueError, "invalid attack owner"):
            single_owner(r)

    def test_solo_boss_cannot_be_filtered(self):
        with self.assertRaisesRegex(ValueError, "solo boss"):
            measure([row(1, 0, 0)], {(1, 10): [False]}, defaultdict(set), set(), {})

    def test_side_gap_must_be_current(self):
        line = "[tf-contact] side attacker=C defender=A angle=0 radius=3018.4 tick={} selected=B"
        sides = side_contacts(["[tf-overlap] tick=1 defender=A selected=B gap=-0.194 allowance=0 skip=0",
                               line.format(1), line.format(2)])
        self.assertEqual(sides[1], [(12, 10, 11, 3018.4, -.194)])
        self.assertIsNone(sides[2][0][-1])

    def test_unchecked_secondary_fails(self):
        r = dict(row(1, 0, 0), wave=2)
        with self.assertRaisesRegex(ValueError, "unchecked side"):
            measure([r], {}, defaultdict(set), set(), {1: [(12, 10, 11, 1000, None)]})
