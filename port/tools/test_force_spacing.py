"""Synthetic two-soldier observations for the floor spacing report."""
from contextlib import redirect_stdout
from io import StringIO
import json
from pathlib import Path
import runpy
import struct
from tempfile import TemporaryDirectory
import unittest


compare = runpy.run_path(str(Path(__file__).resolve().parents[2] / "QA" / "Compare.py"))


def expanded(hp, hit=False):
    sample = bytearray(32772)

    def put(offset, value, fmt="i"):
        struct.pack_into("<" + fmt, sample, offset+4, value)

    put(0x4A00 + 0x900 + 0x300 + 0x400 + 0x6F0, 151)
    put(0x18, 7, "h")
    for slot, (life, x, z) in enumerate(((130, 100, -50), (20, 1636, -50), (hp, -440, 670))):
        base = 0x188C * slot
        put(base+0x3F4, life << 16)
        put(base+0xF68, x)
        put(base+0xF70, z)
    if hit:
        put(base+0xCE, 1, "B")
        put(base+0x168+33, 1, "B")
        put(base+0x168+30, 14, "h")
    return sample


def classic(t, hp, gen=1, on_stage=True):
    lead = dict(id=1, gen=1, live=1, hp=20, range=1536, along=1536, depth=0,
                strike=0, sent=0, move=0, frame=0, onStage=1)
    partner = dict(lead, id=2, gen=gen, hp=hp, live=bool(hp and on_stage),
                   onStage=on_stage, range=900, along=-540, depth=-720)
    return json.dumps(dict(tick=t, chapter=0, boss=0, hp=130, along=100, depth=-50,
                           axes=[0, 0], enemies=[lead, {}, {}, partner])) + "\n"


class Spacing(unittest.TestCase):
    def load_pair(self, ref, run):
        with TemporaryDirectory() as tmp:
            path = Path(tmp)
            (path / "samples.bin").write_bytes(b"".join(ref))
            (path / "gameplay.jsonl").write_text("".join(run))
            return [("ref", list(compare["reference"](path, pressure=True))),
                    ("run", list(compare["classic"](path, contacts={})))]

    def test_matched_positions_include_idle_actors_and_exclude_absent_and_ko(self):
        samples = self.load_pair([expanded(20), expanded(20), expanded(6, True), expanded(0, True)],
                                 [classic(0, 0), classic(1, 20), classic(2, 20), classic(3, 20)])
        for _, rows in samples:
            self.assertEqual(rows[1].fighters[1].position, (-540, 720))
        samples[1][1][3].life = 0
        output = StringIO()
        with redirect_stdout(output):
            compare["spacing"](samples, 4)
        report = output.getvalue()
        for label in ("ref", "run"):
            self.assertIn(f"{label} | 1 | 3 | 1536 | 1536 | 0 | 0 | 0 | 0 | 0", report)
            self.assertIn(f"{label} | 2 | 2 | 900 | 540 | 720 | 0 | 2", report)
            self.assertIn(f"{label} | 2 | 2197 | 2 | 0", report)
        self.assertIn("ref | 2 | 2 | 900 | 540 | 720 | 0 | 2 | 2 | 1", report)

    def test_loss_requires_victim_damage_or_same_onstage_generation(self):
        samples = self.load_pair([expanded(20), expanded(6), expanded(0), expanded(20)],
                                 [classic(0, 20), classic(1, 6, 2), classic(2, 0, 2, False),
                                  classic(3, 20, 3), classic(4, 6, 3), classic(5, 0, 3)])
        losses = [[r.fighters[1].hp_after_loss for r in rows] for _, rows in samples]
        self.assertEqual(losses, [[None]*4, [None]*4 + [6, 0]])

    def test_lead_ko_includes_simultaneous_player_hit_once(self):
        ref = expanded(20)
        struct.pack_into("<i", ref, 4+0x188C+0x3F4, 0)
        ref[4+0x188C+0xCE] = ref[4+0x188C+0x13C+33] = 1
        struct.pack_into("<h", ref, 4+0x188C+0x13C+30, 23)
        terminal = json.loads(classic(1, 20))
        terminal["enemies"][0].update(hp=0, live=0)
        terminal["hp"] = 114
        last = json.dumps(terminal) + "\n"
        samples = self.load_pair([expanded(20), ref, ref], [classic(0, 20), last, last])
        for _, rows in samples:
            self.assertEqual(len(rows), 2)
            self.assertEqual(rows[-1].fighters[0].hp_after_loss, 0)
            self.assertIsNone(rows[-1].fighters[0].position)
        self.assertEqual(samples[1][1][-1].life, 114)

    def test_interception_suppresses_player_contact_and_score(self):
        verify = runpy.run_path(str(Path(__file__).resolve().parents[2] / "QA" / "Verify.py"))
        log = ("[classic-friendly] tick=11 fromPlayer=0 raw=14 region=4 flags=80400000 "
               "rival=0 frame=1 startup=0 special=0 priorAir=0 native=21 classic=14 points=0 action=296\n")
        self.assertFalse(compare["logged_contacts"](log))
        self.assertFalse(verify["combat_awards"](log))
        with self.assertRaisesRegex(ValueError, "Friendly hit"):
            verify["combat_awards"](log.replace("points=0", "points=140"))
        with self.assertRaisesRegex(ValueError, "Friendly hit"):
            verify["combat_awards"](log.replace("fromPlayer=0", "fromPlayer=1"))

    def test_absent_partner_and_missing_geometry(self):
        samples = self.load_pair([expanded(0)], [classic(0, 0)])
        output = StringIO()
        with redirect_stdout(output):
            compare["spacing"](samples, 1)
        self.assertIn("run | 2 | 0 | - | - | - | - | - | 0 | 0", output.getvalue())
        self.assertNotIn("Pair ticks", output.getvalue())
        samples[1][1][0].fighters[0].position = None
        with self.assertRaisesRegex(ValueError, "Missing floor offsets"), redirect_stdout(output):
            compare["spacing"](samples, 1)


if __name__ == "__main__":
    unittest.main()
