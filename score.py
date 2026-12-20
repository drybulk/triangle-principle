"""Written time, in quarter notes. No playback or model settings in the data."""
from fractions import Fraction
import json
from pathlib import Path

DATA = Path(__file__).resolve().parent / "data"
SONGS = json.loads((DATA / "notes.json").read_text(encoding="utf8"))
STARTS = json.loads((DATA / "starts.json").read_text(encoding="utf8"))


def play(song, rate=4):
    """Yield tick, retained score row (0 between rows), and observed edges."""
    sequence = song["seq"]
    offsets = STARTS[str(song["id"])]
    assert len(sequence) == len(offsets)
    previous = 0
    for index, (r, s) in enumerate(zip(sequence, sequence[1:]), 1):
        position = Fraction(offsets[index]) * rate if rate else Fraction(index)
        if position.denominator != 1 or position <= previous:
            raise ValueError("Choose a rate resolving every score onset")
        for tick in range(previous + 1, int(position)):
            yield tick, 0, set()
        edges = {(a, b) for a, b in zip(r, s)
                 if a != b and "rest" not in (a, b)}
        previous = int(position)
        yield previous, index + 1, edges
