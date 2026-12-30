"""Behaviour checks including invalid input and a real subtitle render."""

import re
import subprocess
import tempfile
import unittest
from pathlib import Path

from check import ROOT, check_video
from score import DURATION, UNIT, song, vowels


class ProjectTests(unittest.TestCase):
    def test_syllables(self):
        for start, line, notes, onsets, stop, role in song:
            with self.subTest(line=line):
                self.assertEqual(len(vowels(line)), len(onsets))
                self.assertEqual(onsets, sorted(set(onsets)))
                self.assertLess(onsets[-1], stop)
                self.assertTrue(all(0 <= x < 32 for x, _ in notes))
                self.assertIn(role, range(4))
                self.assertLessEqual(start + stop * UNIT, DURATION)

    def test_supplied_clip(self):
        check_video(ROOT / "docs/media/preview.mp4", 960, 540, 14)

    def test_readme_links(self):
        for name in [
            "README.md",
            "README.en.md",
            "docs/production.md",
            "docs/credits.md",
        ]:
            path = ROOT / name
            for ref in re.findall(r"\]\(([^)]+)\)", path.read_text(encoding="utf-8")):
                if not ref.startswith(("https://", "#")):
                    self.assertTrue(
                        (path.parent / ref.split("#")[0]).exists(), f"{name}: {ref}"
                    )

    def test_bad_lip_data_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            Path(tmp, "cue.dat").write_bytes(b"x" * 24)
            res = subprocess.run(
                [str(ROOT / "build/film"), "320", "180", "24", "0", "1"],
                cwd=tmp,
                capture_output=True,
            )
            self.assertEqual(res.returncode, 3)
            self.assertEqual(res.stdout, b"")

    def test_chorus(self):
        path = ROOT / "build/chorus.mp4"
        check_video(path, 640, 360, 2)

        # Decode the whole clip and verify both sound and visible movement.
        def decode(*args):
            return subprocess.check_output(
                ["ffmpeg", "-v", "error", "-xerror", "-i", str(path), *args, "-"]
            )

        pixels = decode(
            "-an", "-vf", "scale=80:45", "-pix_fmt", "gray", "-f", "rawvideo"
        )
        span = 80 * 45
        self.assertEqual(len(pixels), span * 48)
        self.assertGreater(
            sum(abs(a - b) for a, b in zip(pixels[:span], pixels[-span:])), 10000
        )
        sound = decode("-vn", "-ar", "8000", "-ac", "1", "-f", "s16le")
        self.assertGreater(len(set(sound)), 80)


if __name__ == "__main__":
    unittest.main()
