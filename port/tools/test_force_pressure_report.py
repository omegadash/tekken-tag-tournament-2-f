"""Check the two-slot pressure report with synthetic observations only."""

from contextlib import redirect_stdout
from io import StringIO
import json
from pathlib import Path
import runpy
import struct
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch


compare = runpy.run_path(str(Path(__file__).resolve().parents[2] / "QA" / "Compare.py"))
Fighter, Tick = compare["Fighter"], compare["Tick"]
activities, aligned_count = compare["activities"], compare["aligned_count"]


def tick(lead=0, partner=0, *, axis=1, hp=100, contacts=()):
    fighters = (Fighter(lead, 0, 0, True, 0, 800),
                Fighter(partner, 0, 0, True, 0, 1200))
    return Tick(800, hp, 0, bool(lead), axis, 20, 0, 0, fighters, contacts)


class PressureReport(unittest.TestCase):
    def test_travel_from_contact(self):
        rows = [tick(), tick(contacts=((2, "hit", 23),))] + [tick() for _ in range(38)]
        for i, row in enumerate(rows):
            row.x, row.z = 3 * i, -4 * i
        self.assertEqual(compare["reaction_distances"](rows, 1), [5, 40, 75, 125, 160, 190])

    def test_reactions_stop_at_contact_health_or_truncation(self):
        rows = [tick(contacts=((1, "hit", 10),))] + [tick() for _ in range(40)]
        travel = compare["reaction_distances"]
        partial = [0, None, None, None, None, None]
        self.assertEqual(travel(rows[:8], 0), partial)
        rows[8].life -= 1
        self.assertEqual(travel(rows, 0), partial)
        rows[8] = tick(contacts=((2, "guard", 0),))
        self.assertEqual(travel(rows, 0), partial)
        rows[0].contacts += rows[8].contacts
        self.assertEqual(travel(rows, 0), [None] * 6)
        rows[0] = tick(hp=0, contacts=((1, "hit", 10),))
        self.assertEqual(travel(rows, 0), [None] * 6)

    def test_unattributed_reaction_has_no_guessed_action(self):
        rows = [tick(contacts=((0, "hit", 12),)), tick()]
        rows[0].fighters[1].action = 300
        buf = StringIO()
        with redirect_stdout(buf):
            compare["reactions"]([("Test", rows)], 1)
        self.assertIn("Test | 0 | ? | ? | hit | 12 | - | -", buf.getvalue())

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

    def test_gate_summary_cli(self):
        def expanded(t, life):
            frame = bytearray(32772)

            def put(offset, value, fmt="i"):
                struct.pack_into("<" + fmt, frame, 4+offset, value)

            script = 0x4A00 + 0x900 + 0x300 + 0x400
            put(script+0x6F0, 151+t)
            put(script-0x400+0xAC, 1)
            put(script+0x6D0, 2)
            put(0x18, 7, "h")
            put(0x3F4, life << 16)
            put(0x188C+0x3F4, 150 << 16)
            put(0x4A00+0x118+4, 0x10, "H")
            if t == 1:
                # Only the second contact record is populated. A guard
                # need not reduce player HP even when power is positive.
                put(0xCE, 1, "B")
                put(0x168+28, 30, "h")
                for field in (32, 33, 34):
                    put(0x168+field, 1, "B")
            return frame

        def native(t, life):
            enemy = dict(gen=1, live=1, hp=150, range=900, move=1, frame=t,
                         command=0x4002, strike=0, sent=int(t > 0))
            row = dict(tick=90+t, chapter=1, boss=1, hp=life, axes=[1, 0],
                       along=0, depth=0, enemies=[{}, enemy])
            return json.dumps(row) + "\n"

        with TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "samples.bin").write_bytes(b"".join(
                expanded(t, hp) for t, hp in enumerate([130, 130, 118, 0])))
            run = root / "Classic"
            run.mkdir()
            (run / "game.log").write_text(
                "[tf-select] fighter=7 stage=2 confirmed\n"
                "[classic-hit] tick=90 fromPlayer=1 flags=00000000 raw=13 classic=7\n"
                "[classic-hit] tick=91 fromPlayer=0 flags=80400000 raw=25 classic=19\n"
                "[classic-hit] tick=91 fromPlayer=0 flags=10000000 raw=11 classic=0\n")
            (run / "gameplay.jsonl").write_text("".join(
                native(t, hp) for t, hp in enumerate([130, 130, 111, 92])))

            def invoke(*options):
                args = ["Compare.py", str(root), str(run), "--chapter", "1", "--ticks", "3", *options]
                output = StringIO()
                with patch("sys.argv", args), redirect_stdout(output):
                    compare["main"]()
                return output.getvalue()

            summary = invoke("--gate-summary")
            self.assertIn("3 shared ticks (0 to 2)", summary)
            self.assertIn("Expanded | 0 | 1 | guard | 30 | 0 | [(2, 12)] | 118", summary)
            self.assertIn("Classic | 1 | 1 | hit | 25 | 19 | [(2, 19)] | 111", summary)
            self.assertEqual(summary, invoke("--boss", "--gate-summary"))
            ordinary = invoke("--gate-boss")
            self.assertIn("Start range", ordinary)
            self.assertNotIn("First contact", ordinary)

    def test_legacy_contact_without_power(self):
        log = "[classic-hit] tick=7 fromPlayer=0 flags=10000000 classic=1"
        self.assertEqual(compare["logged_contacts"](log), {7: [(0, "guard", 1)]})
        self.assertEqual(compare["logged_contacts"](log, include_power=True), {7: [(0, "guard", 1, None)]})

    def test_gate_summary_excludes_late_events_and_keeps_unlogged_losses(self):
        samples = [("ref", [tick(), tick(hp=91)]),
                   ("run", [tick(), tick(), tick(0x4000, hp=85, contacts=((1, "hit", 15),))])]
        output = StringIO()
        with redirect_stdout(output):
            compare["gate_summary"](samples, aligned_count(samples))
        self.assertIn("ref | - | - | - | - | - | [(1, 9)] | 91", output.getvalue())
        self.assertIn("run | - | - | - | - | - | [] | 100", output.getvalue())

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
