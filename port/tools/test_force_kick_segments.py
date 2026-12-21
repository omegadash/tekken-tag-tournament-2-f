import math
import unittest

from check_force_jun_reach import BODY
from check_force_kick_segments import above, align, analyze, axes


class SegmentTests(unittest.TestCase):
    def setUp(self):
        self.row = dict(root=[0, 0], facing=math.pi/2)
        self.enemy = dict(along=1000, depth=600, facing=-math.pi/2)
        self.root = [0, 0, 0, 1000, 0, 600]
        self.hurt = [[1000, 0, 600, 100, 10000, 100] for _ in range(14)]
        self.rig = {j:(1080, 0, 0) for link in BODY for j in link[:2]}
        self.rig.update({18:(1080, 175, 0), 19:(1080, 350, 0)})
        self.start = {19:(1080, 400, 0)}
        self.guard = {j:(1000, 0, 600) for j in self.rig}

    def measure(self, gate=-20):
        attack = [self.start[19]+self.rig[19], self.rig[17]+self.rig[19]]
        pairs = [(self.start, self.guard), (self.rig, self.guard)]
        return analyze(self.row, self.enemy, (self.root, attack, self.hurt), pairs, gate)

    def test_height_rules_out_sweep(self):
        result = self.measure()
        self.assertTrue(result["onlySecond"])
        self.assertEqual(result["above"], 250)
        sweep, leg, thigh, shin, hip = result["gaps"]
        self.assertEqual(sweep, [None]*3)
        self.assertGreater(leg[0], 0)
        self.assertEqual(leg[1:], [-20, -13.81])
        self.assertEqual(thigh, leg)
        self.assertEqual(hip, leg)
        self.assertEqual(shin, sweep)

    def test_shared_endpoint_at_top_is_not_exclusive(self):
        self.rig[19] = (1080, 100, 0)
        result = self.measure()
        self.assertFalse(result["onlySecond"])
        self.assertEqual(result["gaps"][0], result["gaps"][1])

    def test_highest_volume_matters(self):
        self.hurt[-1][1] = 300
        self.assertEqual(above(self.start[19]+self.rig[19], self.hurt), -50)

    def test_side_sign_and_rotation(self):
        right, offset = axes([0,0,0,300,0,-400], dict(along=-400, depth=-300))
        self.assertEqual(right, (0,1))
        self.assertEqual(offset, -500)
        self.assertEqual(align([5,30,7], [2,0,3], 0, -1, offset), (-504,30,3))

    def test_bad_gate_and_facing(self):
        with self.assertRaisesRegex(ValueError, "strict gap"):
            self.measure(-200)
        self.row["facing"] = 0
        with self.assertRaisesRegex(ValueError, "tie-break"):
            self.measure()

    def test_reject_stale_geometry(self):
        self.enemy["depth"] = 800
        with self.assertRaisesRegex(ValueError, "floor range"):
            self.measure()

    def test_reject_wrong_hip(self):
        self.rig[17] = (1080, 5, 0)
        with self.assertRaisesRegex(ValueError, "hip-to-ankle"):
            analyze(self.row, self.enemy,
                    (self.root, [self.start[19]+self.rig[19], (1080,0,0)+self.rig[19]], self.hurt),
                    [(self.start, self.guard), (self.rig, self.guard)], -20)

    def test_strict_alone_does_not_prove_side_contact(self):
        self.rig[17] = (1000, 0, 0)
        with self.assertRaisesRegex(ValueError, "side contact"):
            self.measure(-100)
