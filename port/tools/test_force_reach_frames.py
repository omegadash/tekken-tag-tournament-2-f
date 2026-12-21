import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

from check_force_reach_frames import captures, offsets, project, synchronized


class FrameTests(unittest.TestCase):
    def test_stationary_matrix_does_not_vote(self):
        views = {i: {"vp": [1]} for i in range(12)}
        self.assertFalse(offsets({6: (3, 4, None)}, views, {4: {(1,)}}))

    def test_offset_uses_present_not_swap(self):
        views = {i: {"vp": [i]} for i in range(12)}
        votes = offsets({6: (3, 4, None)}, views, {3: {(6,)}, 4: {(5,)}})
        self.assertEqual(votes, {-1: 1})

    def test_corrected_window(self):
        frames = {k: (100+k, 200+k, None) for k in range(2,5)}
        pub = {k: {"vp": [k]} for k in range(1,4)}
        draws = {201+k: {(k,)} for k in range(1,4)}
        self.assertEqual(synchronized(3, frames, pub, draws, -1)[2][:2], (104,204))
        draws[203] = {(8,)}
        with self.assertRaisesRegex(ValueError, "camera mismatch"):
            synchronized(3, frames, pub, draws, -1)
        frames[3] = (105,203,None)
        with self.assertRaisesRegex(ValueError, "nonconsecutive"):
            synchronized(3, frames, pub, draws, -1)

    def test_projection(self):
        cam = dict(eye=[0,0,1000], target=[0,0,0], projection=[0x3f800000]*16)
        self.assertEqual(project(cam, (0,0,0)), (640,360,.36))
        self.assertEqual(project(cam, (500,500,0))[:2], (960,180))
        with self.assertRaises(ValueError):
            project(cam, (0,0,1100))

    def test_partial_bitmap(self):
        with TemporaryDirectory() as tmp:
            (Path(tmp)/"pose_7_swap_9_present_9.bmp").touch()
            with self.assertRaisesRegex(ValueError, "bad capture"):
                captures(Path(tmp))
