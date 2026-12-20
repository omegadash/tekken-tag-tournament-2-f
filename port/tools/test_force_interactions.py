"""Negative controls for Jun contact and damage signatures."""
import unittest

from check_force_interactions import contacts, depth_cancel, evidence, impacts, reversal


def row():
    return dict(hp=120, enemies=[
        dict(id=i, gen=i, hp=90, live=True, entry=False) for i in (1, 2)])


class InteractionTests(unittest.TestCase):
    def test_pair_log_repeats_are_not_extra_victims(self):
        line = "[tf-contact] side attacker=AB defender=02 angle=0 radius=40 tick=57 selected=02"
        self.assertEqual(contacts([line, line]), {57: {(171, 2)}})

    def test_contact_requires_actual_damage_and_matching_attacker(self):
        a, b = row(), row()
        pairs = {(99, 1), (99, 2)}
        self.assertEqual(impacts(a, b, pairs), [])
        for e in b["enemies"]:
            e["hp"] -= 9
        self.assertEqual(impacts(a, b, pairs), [{0: 9, 1: 9}])
        separate = impacts(a, b, {(99, 1), (98, 2)})
        self.assertEqual(sorted(map(len, separate)), [1, 1])
        self.assertFalse(impacts(a, b, {(2, 1), (1, 2)}))

    def test_no_credit_for_entry_or_reused_slot(self):
        for change in (dict(live=False), dict(entry=True), dict(gen=4), dict(id=4)):
            a, b = row(), row()
            a["enemies"][0].update(change)
            b["enemies"][0]["hp"] -= 20
            self.assertFalse(impacts(a, b, {(99, 1)}))

    def test_depth_needs_accepted_movement_and_cancelled_strike(self):
        a, b = row(), row()
        a["enemies"][0].update(role="windup", timer=1, depth=-165)
        b.update(axes=[0, 1], accepted=[13, 20], motion="step")
        e = b["enemies"][0]
        e.update(role="approach", strike=False, sent=False, depth=-180)
        self.assertFalse(depth_cancel(a, b, 0))
        e["depth"] = -200
        self.assertTrue(depth_cancel(a, b, 0))
        e["sent"] = True
        self.assertFalse(depth_cancel(a, b, 0))
        e["sent"] = False
        b["accepted"] = [0, 0]
        self.assertFalse(depth_cancel(a, b, 0))

    def test_wake_kick_requires_floor_and_no_return_to_walk(self):
        rows = []
        for t, posture in enumerate((12, 12, 14, 5)):
            r = row()
            r.update(wave=5, tick=t, posture=posture, shapes=2, canWalk=False, frame=t)
            for e in r["enemies"]:
                e.update(role="approach", strike=False, posture=3)
            rows.append(r)
        rows[-1]["enemies"][1]["hp"] -= 13
        log = {3: {(99, 2)}}
        kick = ("wake_kick_vs_boss", (0, 3, 13))
        self.assertIn(kick, list(evidence(rows, log)))
        self.assertNotIn(kick, list(evidence(rows, {})))
        rows[2]["canWalk"] = True
        self.assertNotIn(kick, list(evidence(rows, log)))
        rows[2]["canWalk"] = False
        for r in rows[:2]:
            r["posture"] = 25
        self.assertFalse(list(evidence(rows, log)))

    def test_reversal_requires_all_pulses_without_a_trade(self):
        w = [row() for _ in range(87)]
        for j, damage in [(28, 5), (60, 7), (86, 23)]:
            for r in w[j:]:
                r["enemies"][0]["hp"] -= damage
        self.assertTrue(reversal(w, 0))
        self.assertFalse(reversal(w[:-1], 0))
        w[30]["hp"] -= 10
        self.assertFalse(reversal(w, 0))


if __name__ == "__main__":
    unittest.main()
