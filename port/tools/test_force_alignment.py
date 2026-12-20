"""Synthetic controls for the offline secondary-hit alignment audit."""
import math
import unittest

from check_force_alignment import clearance, compare, contacts, geometry


class Alignment(unittest.TestCase):
    def test_clips_to_height_before_measuring_horizontal_gap(self):
        body = [(0, 0, 0, 1, 1, 1)]
        self.assertEqual(clearance([(0, 4, 0, 4, 0, 0)], body), 2)
        self.assertEqual(clearance([(4, 0, 0, 0, 4, 0)], body), 2)
        self.assertTrue(math.isinf(clearance([(0, 2, 0, 1, 2, 0)], body)))

    def test_projection_ignores_only_depth(self):
        attack = [(0, 0, 0, 5, 0, 0)]
        body = [(4, 0, 6, 1, 1, 1)]
        self.assertEqual(clearance(attack, body), 5)
        for sign in (-1, 1):
            self.assertEqual(clearance(attack, body, (sign, 0)), -1)
        self.assertEqual(clearance(attack, body, (0, 1)), 5)

    def test_stationary_point_tangent_and_empty_volume(self):
        attack = [(0, 0, 0, 0, 0, 0)]
        self.assertEqual(clearance(attack, [(1, 0, 0, 1, 1, 1)]), 0)
        self.assertTrue(math.isinf(clearance(attack, [(0, 0, 0, 0, 0, 0)])))

    def test_both_adjustments_needed(self):
        raw = ([0, 0, 0, 6, 0, 8], [(0, 0, 0, 0, 0, 9)], [(6, 0, 8, 1, 1, 1)])
        side = ([0, 0, 0, 10, 0, 0], [(0, 0, 0, 9, 0, 0)], [(9, 0, 0, 1, 1, 1)])
        gaps = compare(raw, side, 10)
        for field in ("original", "projected", "attack_only", "defender_only"):
            self.assertGreater(gaps[field], 0)
        self.assertLess(gaps["aligned"], 0)
        with self.assertRaisesRegex(ValueError, "separation"):
            compare(raw, side, 12)

    def test_reject_truncated_geometry(self):
        with self.assertRaisesRegex(ValueError, "geometry"):
            geometry("[geometry] 1 FF native 1 20 1 0 1 2".split())

    def test_exclude_selected_unlocked_and_stale_contacts(self):
        sample = "[geometry] 7 FF native 1 20 1 " + "0 " * 12 + "0 0 0 1 1 1 " * 14
        hit = "[tf-contact] native attacker=AA defender=FF angle=0 radius=9 tick=7 selected="
        for selected in ("FF", "00"):
            self.assertEqual(list(contacts([sample, hit + selected])), [])
        self.assertFalse(list(contacts([sample, hit.replace("tick=7", "tick=8") + "BB"])))
        self.assertEqual(len(list(contacts([sample, hit + "BB"]))), 1)
        with self.assertRaisesRegex(ValueError, "native hit"):
            list(contacts([sample.replace("0 0 0 1 1 1 ", "5 0 0 1 1 1 "), hit + "BB"]))


if __name__ == "__main__":
    unittest.main()
