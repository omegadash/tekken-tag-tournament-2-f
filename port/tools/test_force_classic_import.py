"""Synthetic command graphs for the Classic Force damage importer."""
import runpy
from pathlib import Path
import unittest

match = runpy.run_path(str(Path(__file__).resolve().parents[2] / "Import-Force.py"))["matched_attacks"]


class PowerPaths(unittest.TestCase):
    def setUp(self):
        # A simple two-command string and automatic ender. These fixtures
        # are synthetic and do not depend on any game or generated table.
        self.first = {0: (0, 0, 0, {0x201: {1}}),
                      1: (11, 1, 8, {2: {2}}),
                      2: (22, 1, 4, {0x10: {3}}),
                      3: (33, 1, 9, {})}
        self.second = {0: (0, 0, 0, {0x201: {1}}, ""),
                       1: (9, 1, 12, {2: {2}}, "opener"),
                       2: (10, 1, 7, {0x10: {3}}, "second"),
                       3: (23, 1, 9, {}, "follow")}

    def mapped(self):
        return list(match((0, self.first.__getitem__), (0, self.second.__getitem__)))

    def test_string_and_automatic_ender(self):
        self.assertEqual(self.mapped(), [('"follow"', 23, 33), ('"opener"', 9, 11),
                                         ('"second"', 10, 22)])

    def test_incompatible_starts_block_descendants(self):
        for candidate in [(9, 1, 13), (9, 2, 8), (0, 1, 12), (9, 1, 0)]:
            with self.subTest(candidate=candidate):
                self.second[1] = (*candidate, {2: {2}}, "opener")
                self.assertFalse(self.mapped())

    def test_branch_and_automatic_hit_must_agree(self):
        self.second[2][3].clear()
        self.assertEqual(self.mapped(), [('"opener"', 9, 11)])
        self.first[0][3][0x201].add(2)
        self.assertFalse(self.mapped())

    def test_conflicting_powers_for_same_move_are_excluded(self):
        self.first[0][3][0x202] = {4}
        self.second[0][3][0x202] = {1}
        self.first[4] = (6, 1, 10, {})
        self.assertEqual(self.mapped(), [('"follow"', 23, 33), ('"second"', 10, 22)])


if __name__ == "__main__":
    unittest.main()
