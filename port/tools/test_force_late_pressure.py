"""Synthetic regression cases for the late-wave gameplay audit."""
import unittest
from check_force_late_pressure import measure


def sample(tick, *, hidden=(), entering=(), generation=1, strike=False,
           posture=3, walk=True, hp=100, owner=0):
    return dict(tick=tick, posture=posture, down=posture >= 12, canWalk=walk,
                hp=hp, playerInFrame=hp > 0, owner=owner,
                enemies=[dict(gen=generation, live=True, entry=i in entering,
                              inFrame=i not in hidden, strike=strike and i == 0, sent=False)
                         for i in range(2)])


class LatePressure(unittest.TestCase):
    def test_streak_belongs_to_one_generation(self):
        result = measure([sample(1, hidden=[0], entering=[0]), sample(2, hidden=[0]),
                          sample(3, hidden=[0, 1]), sample(4, hidden=[1]),
                          sample(5, hidden=[1], generation=2)])
        self.assertEqual((result["outside"], result["longest"]), (4, 2))

    def test_hidden_support_and_hidden_attacker(self):
        for slot in (0, 1):
            result = measure([sample(1, strike=True), sample(2, hidden=[slot], hp=95)])
            self.assertEqual(result["drops_with_enemy_outside"], 1)
            self.assertEqual(bool(result["review"]), slot == 0)

    def test_early_command_is_not_a_successful_wake(self):
        result = measure([sample(1, posture=12, walk=False),
                          sample(2, posture=2, walk=False, strike=True),
                          sample(3), sample(4, strike=True)])
        self.assertEqual(result["review"], [(2, "strike before walking", 0)])
        self.assertFalse(result["walk_to_strike"])

    def test_floor_recovery_and_lethal_sample(self):
        result = measure([sample(1, posture=12, walk=False), sample(2),
                          sample(3, strike=True), sample(4, hp=0)])
        self.assertEqual(result["walk_to_strike"], [1])
        self.assertEqual(result["lethal"], [4])
        self.assertFalse(result["review"])

    def test_buffered_attack_ends_protection_without_claiming_a_walk(self):
        attack = dict(sample(2, posture=1, walk=False), shapes=2)
        result = measure([sample(1, posture=14, walk=False), attack,
                          sample(3, walk=False, strike=True)])
        self.assertEqual(result["attack_returns"], 1)
        self.assertFalse(result["launch_only"] or result["review"])

    def test_automatic_run_and_protected_windup(self):
        r = dict(sample(1), wakeProtected=True)
        r["enemies"][0].update(autoRunAttack=True, role="windup")
        self.assertEqual(len(measure([r])["review"]), 2)

    def test_trade_requires_visible_same_generation_immediately_before_ko(self):
        for hidden, generation in [((), 1), ((0,), 1), ((), 2)]:
            before = sample(1, hidden=hidden, strike=True)
            hit = sample(2, hp=91, generation=generation)
            hit["enemies"][0].update(live=False, hp=0, inFrame=False)
            result = measure([before, hit])
            self.assertEqual(bool(result["review"]), bool(hidden) or generation != 1)

    def test_stale_or_unowned_command(self):
        result = measure([sample(1, strike=True, owner=1), sample(2, generation=2, hp=90)])
        self.assertEqual(len(result["review"]), 2)


if __name__ == "__main__":
    unittest.main()
