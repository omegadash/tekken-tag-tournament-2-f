"""Regression controls for overlap diagnostics and KO follow-through."""
import unittest

from check_force_alignment import records
from check_force_overlap import decisions


GATE = "[tf-overlap] tick=5 defender=02 selected=01 gap=8.64 allowance=10 skip=0 retained=0"
SIDE = "[tf-contact] side attacker=FF defender=02 angle=0 radius=2010 tick=5 selected=01"


class Overlap(unittest.TestCase):
    def test_allowance_and_scope(self):
        gates, hits, _, _ = decisions([GATE, SIDE], 10)
        self.assertEqual(gates[5, 2], [False])
        self.assertIn((255, 2), hits[5])
        for bad in ("selected=02", "selected=00"):
            with self.assertRaisesRegex(ValueError, "scope"):
                decisions([GATE.replace("selected=01", bad)], 10)
        with self.assertRaisesRegex(ValueError, "decision"):
            decisions([GATE.replace("skip=0", "skip=1")], 10)

    def test_no_side_hit_after_skip(self):
        skip = GATE.replace("allowance=10 skip=0", "allowance=0 skip=1")
        with self.assertRaisesRegex(ValueError, "skipped"):
            decisions([skip, SIDE], 0)

    def test_ko_continuation_is_distinct_from_unlocked_contact(self):
        hit = SIDE.replace("selected=01", "selected=00")
        _, _, counts, unlocked = decisions([GATE.replace("retained=0", "retained=1"), hit], 10)
        self.assertEqual(counts["post_ko_queries"], 1)
        self.assertFalse(unlocked)
        self.assertIn((5, 2), decisions([hit], -1)[3])

    def test_input_message_inside_geometry(self):
        parts = ["[geometry] 1 FF native 1 20 1 -1.0[input] buttons 0008 visible at 31.5 ms\n",
                 " 0.500 1.500\n"]
        self.assertEqual(list(records(parts)), ["[geometry] 1 FF native 1 20 1 -1.0 0.500 1.500\n"])
        with self.assertRaisesRegex(ValueError, "interruption"):
            list(records(parts[:1]))

    def test_wait_messages_inside_geometry(self):
        wait = "[longwait] NtWait obj=FF lr=AA bt: 42 22 00\n"
        prefix = "[geometry] 1 FF native 1 20 1 1.0"
        self.assertEqual(list(records([prefix + wait, wait, " 2.0"])), [prefix + " 2.0"])
        with self.assertRaisesRegex(ValueError, "interruption"):
            list(records([prefix + "[unknown] text", " 2.0"]))

    def test_mode_mismatch(self):
        with self.assertRaisesRegex(ValueError, "diagnostics"):
            decisions([SIDE], 0)
        with self.assertRaisesRegex(ValueError, "scope"):
            decisions([GATE], -1)


if __name__ == "__main__":
    unittest.main()
