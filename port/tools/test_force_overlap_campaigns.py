"""Controls for deliberate RB events in the paired campaign audit."""
import unittest

from check_force_overlap_campaigns import compare_queries, target_events


def sample(t, target, rb=0, pending=0):
    return dict(tick=t, target=target, rb=rb, pending=pending, free=target < 0,
                pin=target >= 0, enemies=[
                    dict(live=True, id=i+5, gen=i+1, entry=False) for i in (0, 1)])


class CampaignControls(unittest.TestCase):
    def test_only_open_interval_above_zero_through_ten(self):
        lines = [f"[tf-overlap] tick=4 defender={i:02X} selected=FF gap={gap} "
                 f"allowance=10 skip={int(gap > 10)}"
                 for i, gap in enumerate((-1, 0, .001, 10, 10.001), 1)]
        near, allowed = compare_queries(lines)
        self.assertEqual(near[4], 2)
        self.assertEqual(allowed, {(4, 3), (4, 4)})
        strict = ["[tf-overlap] tick=9 defender=01 selected=02 gap=6 allowance=0 skip=1"]
        self.assertEqual(compare_queries(strict), ({9: 1}, set()))

    def test_direct_and_deferred_cycle(self):
        start = sample(1, 0)
        direct = sample(2, 1, 1)
        self.assertEqual(list(target_events([start, direct])), [("cycle", 2)])
        wait = sample(2, 0, 1, 1)
        self.assertEqual(list(target_events([start, wait, sample(3, 1)])), [("cycle", 3)])

    def test_entry_is_separate(self):
        row = sample(2, 1, 1)
        row["enemies"][1]["entry"] = True
        self.assertEqual(list(target_events([sample(1, 0), row])), [("entry_cycle", 2)])

    def test_no_credit_for_ko_replacement_or_automatic_transfer(self):
        for change in (dict(live=False), dict(gen=9), dict(id=55)):
            row = sample(2, 1, 1)
            row["enemies"][0].update(change)
            self.assertFalse(list(target_events([sample(1, 0), row])))
        for row in (sample(2, 0, 1), sample(2, 1), sample(2, -1, 1)):
            self.assertFalse(list(target_events([sample(1, 0), row])))

    def test_release_and_relock_require_explicit_actions(self):
        start = sample(1, 0)
        release = sample(2, -1, 3)
        lock = sample(3, 1, 2)
        self.assertEqual(list(target_events([start, release, lock])),
                         [("release", 2), ("relock", 3)])
        self.assertFalse(list(target_events([start, sample(2, -1), lock])))
        self.assertEqual(list(target_events([start, release, sample(3, 1)])),
                         [("release", 2)])


if __name__ == "__main__":
    unittest.main()
