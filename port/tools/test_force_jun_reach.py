import math
import unittest

from check_force_jun_reach import BODY, align, bearing, swept_gap


def rig(x, z):
    return {k:(x,0,z) for link in BODY for k in link[:2]}


class ReachTests(unittest.TestCase):
    def test_alignment_preserves_height_and_length(self):
        j = align({19:(3,8,5)}, (3,2), 0, (1,1), math.pi/2)
        self.assertAlmostEqual(j[19][0], 4)
        self.assertEqual(j[19][1], 8)
        self.assertAlmostEqual(j[19][2], 1)
        self.assertAlmostEqual(bearing({"root":[0,0], "visible":[1,0]}), math.pi/2)

    def test_interior_minimum(self):
        pairs = [(rig(-600,0), rig(0,0)), (rig(600,0), rig(0,0))]
        self.assertEqual(swept_gap(pairs,3), -302)

    def test_shared_motion_and_depth(self):
        pairs = [(rig(0,0), rig(0,400)), (rig(200,0), rig(200,400))]
        self.assertEqual(swept_gap(pairs,2), -302)
        self.assertEqual(swept_gap(pairs,3), 98)
