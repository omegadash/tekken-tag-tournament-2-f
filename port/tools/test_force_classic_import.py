"""Synthetic command graphs for the Classic Force damage importer."""
import runpy
import struct
from pathlib import Path
import unittest

importer = runpy.run_path(str(Path(__file__).resolve().parents[2] / "Import-Force.py"))
match = importer["matched_attacks"]


class RankLabels(unittest.TestCase):
    def setUp(self):
        self.data = bytearray(0x12B98 + 4*20)
        self.labels = ['RED', 'BLUE', 'GREEN', 'VIOLET']
        for index, label in enumerate(self.labels):
            at = 0x12B98 + index*20
            self.data[at-8] = 22+index
            self.data[at:at+len(label)] = label.encode('ascii')

    def test_reads_in_rank_order(self):
        self.assertEqual(importer['soldier_labels'](self.data), self.labels)

    def test_rejects_missing_or_incomplete_record(self):
        for end in (0, 0x12B98, 0x12B98 + 3*20 + 6):
            with self.assertRaises(ValueError):
                importer['soldier_labels'](self.data[:end])

    def test_rejects_wrong_slot_and_non_labels(self):
        for at, value in ((0x12B98-8, 23), (0x12B98+20, 0), (0x12B98+40, 0xff)):
            invalid = self.data.copy()
            invalid[at] = value
            with self.assertRaises(ValueError):
                importer['soldier_labels'](invalid)


class MotionTiming(unittest.TestCase):
    def setUp(self):
        self.local = bytearray(16384)
        self.shared = bytearray(256)
        self.blocks = {20: self.local, -1: self.shared}
        for data in self.blocks.values():
            struct.pack_into("<III", data, 4, 160, 32, 256)
            struct.pack_into("<I", data, 28, 200)
        struct.pack_into("<H", self.local, 160, 0xC000)
        self.local[169] = 31
        self.local[77:79] = bytes([17, 20])
        self.local[200] = 44
        self.shared[200] = 22

    def test_branch_and_return_are_separate(self):
        result = importer["native_attack"](self.blocks, 20, 295)
        self.assertEqual(result[2:], (17, 20, 31, 44))

    def test_shared_motion_and_shared_alias(self):
        duration = importer["animation_ticks"]
        struct.pack_into("<I", self.local, 32, 0x40000000)
        self.assertEqual(duration(self.blocks, 20, 1), 22)
        struct.pack_into("<I", self.local, 260, 0x40000000)
        struct.pack_into("<I", self.shared, 32, 1)
        self.shared[201] = 27
        self.assertEqual(duration(self.blocks, 20, 1), 27)

    def test_long_kick_returns_through_a_second_clip(self):
        struct.pack_into("<I", self.local, 256 + 3813 * 4, 0x40000000)
        self.assertEqual(importer["native_attack"](self.blocks, 20, 3812)[-1], 20 + 22)

    def test_reject_missing_or_empty_animation(self):
        for offset in (1, len(self.local)):
            struct.pack_into("<I", self.local, 32, offset)
            with self.assertRaises(ValueError):
                importer["animation_ticks"](self.blocks, 20, 1)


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
