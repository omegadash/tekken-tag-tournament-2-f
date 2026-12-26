"""Check the two-slot pressure report with synthetic observations only."""

from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
import runpy
import unittest


compare = runpy.run_path(str(Path(__file__).resolve().parents[2] / "QA" / "Compare.py"))
Fighter, Tick = compare["Fighter"], compare["Tick"]
activities, aligned_count = compare["activities"], compare["aligned_count"]


def tick(lead=0, partner=0, *, axis=1, hp=100, contacts=()):
    fighters = (Fighter(lead, 0, 0, True, 0, 800),
                Fighter(partner, 0, 0, True, 0, 1200))
    return Tick(800, hp, 0, bool(lead), axis, 20, 0, 0, fighters, contacts)


class PressureReport(unittest.TestCase):
    def test_button_edges(self):
        # Holding the button, turning and releasing part of a chord
        # are not additional commands. A newly added button is.
        for expanded, shift in ((True, 4), (False, 12)):
            rows = [tick((buttons << shift) | direction)
                    for buttons, direction in [(1, 0), (1, 1), (3, 0), (2, 0), (0, 0), (2, 0)]]
            lead = activities(rows, expanded)[1]
            self.assertEqual((lead.commands, lead.first, lead.interval, lead.quiet), (3, 0, 2.5, 2))

    def test_handoffs_intervals_and_distances(self):
        rows = [tick(), tick(16), tick(), tick(partner=16), tick(), tick(),
                tick(partner=16), tick(16), tick(), tick(), tick()]
        stats = activities(rows, True)
        self.assertEqual((stats[1].interval, stats[2].interval, stats[None].interval), (6, 3, 2))
        self.assertEqual((stats[1].quiet, stats[2].quiet, stats[None].quiet), (5, 4, 3))
        self.assertEqual((stats[1].handoff_interval, stats[2].handoff_interval), (1, 2))
        self.assertEqual((stats[None].handoffs, stats[None].handoff_interval), (2, 1.5))
        self.assertEqual((stats[1].distance, stats[2].distance, stats[None].distance), (800, 1200, 1000))

    def test_simultaneous_commands_are_unordered(self):
        rows = [tick(16), tick(), tick(16, 16), tick(), tick(partner=16)]
        total = activities(rows, True)[None]
        self.assertEqual((total.commands, total.interval, total.handoffs), (4, 2, 0))

    def test_quiet_slot_and_clipped_observation(self):
        stats = activities([tick(), tick(16), tick(), tick()], True)
        self.assertEqual((stats[2].commands, stats[2].first, stats[2].quiet), (0, None, 4))
        self.assertIsNone(stats[2].distance)
        self.assertIsNone(stats[1].interval)
        self.assertEqual(stats[1].quiet, 2)

    def test_contacts_without_attribution(self):
        rows = [tick(), tick(contacts=((1, "hit", 8), (2, "guard", 1), (0, "hit", 4)))]
        stats = activities(rows, False)
        self.assertEqual((stats[1].hits, stats[1].damage), (1, 8))
        self.assertEqual((stats[2].guards, stats[2].damage), (1, 1))
        self.assertEqual((stats[None].hits, stats[None].guards, stats[None].damage), (2, 1, 13))
        output = StringIO()
        with redirect_stdout(output):
            compare["sustained"]([("ref", rows), ("run", [tick(), tick(axis=0, hp=91)])], 2)
        report = output.getvalue()
        self.assertIn("Unassigned contacts 1", report)
        self.assertIn("Horizontal input mismatches 1", report)
        self.assertIn("HP drops without contacts 1", report)

    def test_window_stops_at_first_ko_in_either_run(self):
        samples = [("ref", [tick()] * 600), ("run", [tick()] * 500)]
        self.assertEqual(aligned_count(samples), 400)
        self.assertEqual(aligned_count(samples, through_ko=True), 500)
        samples[0][1][449] = tick(hp=0)
        samples[1][1][419] = tick(hp=0)
        self.assertEqual(aligned_count(samples, through_ko=True), 420)
        self.assertEqual(aligned_count(samples, 350, True), 350)
        self.assertEqual(aligned_count(samples, 520), 500)
        with self.assertRaises(ValueError):
            aligned_count(samples, -1, True)


if __name__ == "__main__":
    unittest.main()
