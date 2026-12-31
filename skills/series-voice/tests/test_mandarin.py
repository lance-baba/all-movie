"""Check the default and historical accent paths offline, without changing the presets."""
import json
from pathlib import Path
import subprocess
import sys
from types import SimpleNamespace
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
import dub


class MandarinTests(unittest.TestCase):
    def plan(self, *args):
        return json.loads(subprocess.check_output([
            sys.executable, str(ROOT / "scripts/dub.py"), str(ROOT / "examples/dialogue.json"),
            "--out", "unused", "--dry-run", *args], text=True))

    def test_style_and_character_stay_independent_of_accent(self):
        for style in dub.STYLES:
            jobs = self.plan("--style", style, "--seeds", "7249", "7250")
            self.assertEqual([x["args"]["speaker"] for x in jobs], ["Dylan"]*2+["Serena"]*2)
            for job in jobs:
                self.assertEqual(job["accent"], "mandarin")
                self.assertEqual(job["args"]["language"], "Chinese")
                self.assertTrue(job["args"]["instruct"].startswith(dub.PREFIX))
                self.assertIn("普通话", job["args"]["instruct"])

    def test_historic_directions_require_explicit_flag(self):
        for style in dub.STYLES:
            for job in self.plan("--style", style, "--legacy-accent"):
                self.assertEqual(job["accent"], "legacy")
                self.assertTrue(job["args"]["instruct"].startswith(dub.HISTORIC[style]))

    def test_only_the_selected_speakers_change(self):
        raw = {"dylan": "beijing_dialect", "serena": False, "eric": "sichuan_dialect"}
        cfg = SimpleNamespace(spk_is_dialect=raw, spk_id={"dylan": 7, "serena": 2},
                              codec_language_id={"chinese": 0})
        m = SimpleNamespace(model=SimpleNamespace(config=SimpleNamespace(talker_config=cfg)))
        before = dub.use_mandarin(m, ["Dylan", "Serena", "Dylan"])
        self.assertEqual(before, {"dylan": "beijing_dialect", "serena": False})
        self.assertEqual(raw["dylan"], "beijing_dialect")
        self.assertEqual(cfg.spk_is_dialect, {**raw, "dylan": False})
        self.assertEqual(cfg.spk_id, {"dylan": 7, "serena": 2})
        with self.assertRaises(RuntimeError):
            dub.use_mandarin(m, ["Vivian"])
        cfg.codec_language_id = {}
        with self.assertRaises(RuntimeError):
            dub.use_mandarin(m, ["Dylan"])


if __name__ == "__main__":
    unittest.main()
