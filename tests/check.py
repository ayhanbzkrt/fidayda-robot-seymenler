"""Validate the performance data or the encoded delivery using the standard library."""

import json
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "audio"))
from score import DURATION, lines, song  # noqa: E402


def require(condition, message):
    if not condition:
        raise ValueError(message)


def timestamp(text):
    h, m, s = text.replace(",", ".").split(":")
    return int(h) * 3600 + int(m) * 60 + float(s)


def probe(path):
    result = subprocess.check_output(
        ["ffprobe", "-v", "error", "-show_streams", "-of", "json", str(path)]
    )
    return {s["codec_type"]: s for s in json.loads(result)["streams"]}


def check_sound(stream, seconds):
    require(
        stream["channels"] == 2 and int(stream["sample_rate"]) == 48000,
        "Expected 48 kHz stereo",
    )
    require(abs(float(stream["duration"]) - seconds) < 0.025, "Audio duration mismatch")


def check_video(path, w, h, seconds):
    streams = probe(path)
    pic = streams["video"]
    require((pic["width"], pic["height"]) == (w, h), "Wrong frame size")
    require(
        pic["pix_fmt"] == "yuv420p" and pic["codec_name"] == "h264", "Unexpected format"
    )
    require(pic["r_frame_rate"] == "24/1", "Expected 24 fps")
    require(int(pic["nb_frames"]) == 24 * seconds, "Missing or extra frames")
    require(
        abs(float(pic["duration"]) - seconds) < 0.001,
        f"Video duration mismatch ({pic['duration']} s)",
    )
    check_sound(streams["audio"], seconds)
    print(f"OK · {seconds} s · {24 * seconds} frames · {w} × {h} · 48 kHz stereo")


def check_assets(folder):
    srt = (folder / "Fidayda.srt").read_text(encoding="utf-8").strip().split("\n\n")
    ass = (folder / "Fidayda.ass").read_text(encoding="utf-8").splitlines()
    events = [a.split(",", 9) for a in ass if a.startswith("Dialogue:")]
    require(len(srt) == len(lines) == len(song) == 23, "Expected 23 lyric lines")
    require(
        len(events) == sum(len(x.split()) for x in lines) == 93, "Expected 93 words"
    )
    cues = (folder / "cue.dat").read_bytes()
    require(len(cues) == DURATION * 120 * 24, "Invalid cue length")
    shapes = list(struct.iter_unpack("<6f", cues))
    require(all(0 <= v <= 1 for row in shapes for v in row), "Invalid mouth value")
    previous = 0
    k = 0
    for j, (block, lyric, info) in enumerate(zip(srt, lines, song), 1):
        index, period, sentence = block.splitlines()
        require(int(index) == j and sentence == lyric, f"Line {j} text mismatch")
        start, end = map(timestamp, period.split(" --> "))
        require(previous <= start < end <= DURATION, f"Line {j} overlaps its neighbour")
        previous = end
        lead = info[-1]
        for i in range(3):
            # Initial consonants can overlap a preceding vowel at a handoff.
            part = shapes[round((start + 0.09) * 120) : round((end - 0.1) * 120)]
            peak = max(a[i] for a in part)
            active = lead == i or lead == 3
            require(
                peak > 0.55 if active else peak < 0.38,
                f"Line {j}, robot {i} cue mismatch",
            )
        cursor = start
        for word in lyric.split():
            event = events[k]
            match = re.search(r"\{[^}]+\}([^{}]+)\{", event[-1])
            require(match and word == match[1], f"Wrong word at event {k + 1}")
            require(lyric == re.sub(r"\{[^}]+\}", "", event[-1]), f"Wrong ASS line {j}")
            a, b = timestamp(event[1]), timestamp(event[2])
            require(
                abs(a - cursor) < 0.012 and a < b <= end + 0.012,
                f"Timing at word {k + 1}",
            )
            k += 1
            cursor = b
        require(abs(cursor - end) < 0.012, f"Line {j} ends early")
    check_sound(probe(folder / "Fidayda.flac")["audio"], DURATION)
    print(f"OK · {len(srt)} lines · {k} words · {len(shapes)} mouth samples per robot")


if __name__ == "__main__":
    if sys.argv[1:2] == ["--video"]:
        check_video(Path(sys.argv[2]), *map(int, sys.argv[3:]))
    else:
        check_assets(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "assets")
