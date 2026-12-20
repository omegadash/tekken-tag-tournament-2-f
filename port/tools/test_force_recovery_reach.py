"""Controls for grounded recovery and secondary contact evidence."""
import unittest

from check_force_recovery_reach import dimensions, grounded, read_log, secondary


def row(tick, posture=13):
    return dict(tick=tick, posture=posture, wakeProtected=True, hp=81,
                axes=[0, 0], canWalk=False, shapes=0, frame=20,
                enemies=[dict(id=i, gen=i, live=True, entry=False, hp=90)
                         for i in (1, 2)])


class RecoveryReach(unittest.TestCase):
    def test_delay_is_separate_from_response(self):
        rows = [row(t) for t in range(12)]
        rows[4]["axes"] = [1, 0]
        rows[10]["posture"] = 14
        rows[11].update(posture=3, canWalk=True)
        event, = grounded(rows, {})
        self.assertEqual(event["duration"], 10)
        self.assertEqual(event["exit"] - event["axis"], 6)
        self.assertFalse(list(grounded(rows[:-1], {})))

    def test_interruption_and_protection(self):
        for change in (dict(hp=72), dict(wakeProtected=False)):
            rows = [row(1), row(2)]
            rows[-1].update(change)
            with self.assertRaisesRegex(ValueError, "exposed"):
                list(grounded(rows, {}))

    def test_kick_requires_damage_and_contact(self):
        rows = [row(1), row(2, 5), row(3, 3)]
        rows[1]["shapes"] = 2
        rows[2]["canWalk"] = True
        hits = {2: [("native", 99, 2, 1111, 2)]}
        self.assertIsNone(next(grounded(rows, hits))["kick"])
        rows[1]["enemies"][1]["hp"] -= 13
        self.assertIsNone(next(grounded(rows, {}))["kick"])
        self.assertEqual(next(grounded(rows, hits))["kick"], (2, 13))

    def test_no_credit_for_target_entry_reuse_or_no_damage(self):
        rows = [row(1, 26), row(2, 26)]
        rows[1]["shapes"] = 2
        hits, geo = read_log(["[tf-contact] side attacker=FF defender=02 "
                              "angle=10 radius=2051.8 tick=2 selected=01"])
        self.assertFalse(list(secondary(rows, hits, geo)))
        rows[1]["enemies"][1]["hp"] -= 6
        self.assertEqual(next(secondary(rows, hits, geo))["damage"], 6)
        for selected in (0, 2):
            same = {2: [("side", 99, 2, 2051.8, selected)]}
            self.assertFalse(list(secondary(rows, same, geo)))
        for change in (dict(gen=4), dict(entry=True), dict(live=False)):
            rows[0] = row(1, 26)
            rows[0]["enemies"][1].update(change)
            self.assertFalse(list(secondary(rows, hits, geo)))

    def test_rotation_and_translation_preserve_radii(self):
        self.assertEqual(dimensions([1, 0, 2, 4, 0, 6, 1, 8, 4, 4, 8, 2]), (5, 3))
        self.assertEqual(dimensions([0, 0, 0, 0, 1, 5, 2, 0, 0, 0, 7, 3]), (5, 3))
        with self.assertRaisesRegex(ValueError, "geometry"):
            read_log(["[geometry] 20 FF native 5 20 2 0"])


if __name__ == "__main__":
    unittest.main()
