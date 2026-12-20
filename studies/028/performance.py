"""Extract ASAP's MAESTRO performance (see PERFORMANCE.md). Requires mido==1.3.3."""
import csv
import hashlib
from io import BytesIO
from pathlib import Path
import sys
from urllib.request import urlopen

REF = "afc815c75c42e83a79c03feb6da8a35e77d4c6b8"
URL = f"https://raw.githubusercontent.com/fosfrancesco/asap-dataset/{REF}/Bach/Prelude/bwv_848/Denisova06M.mid"
DIGEST = "1895498d1c1406e5ec7c6a78e84b3a2b99ff60a5f2ae657986782aaba31607cd"


def extract(data):
    import mido

    if hashlib.sha256(data).hexdigest() != DIGEST:
        raise ValueError("Unexpected MIDI source")
    held = {}
    rows = []
    t = 0.0
    for msg in mido.MidiFile(file=BytesIO(data)):  # merged tracks, tempo-aware seconds
        t += msg.time
        if msg.type not in ("note_on", "note_off"):
            continue
        key = msg.channel, msg.note
        if msg.type == "note_on" and msg.velocity:
            if key in held:
                raise ValueError("Overlapping presses of the same key")
            held[key] = (t, msg.velocity)
        else:
            start, velocity = held.pop(key)
            if start >= t:
                raise ValueError("Nonpositive duration")
            rows.append((start, t, msg.note, velocity))
    if held or len(rows) != 811 or len({r[0] for r in rows}) != 802:
        raise ValueError("Incomplete performance")
    return sorted(rows, key=lambda r: (r[0], r[2]))


if __name__ == "__main__":
    if len(sys.argv) == 2:
        data = Path(sys.argv[1]).read_bytes()
    else:
        with urlopen(URL, timeout=30) as response:
            data = response.read()
    rows = extract(data)
    with Path(__file__).with_name("notes.csv").open("w", newline="") as f:
        writer = csv.writer(f, lineterminator="\n")
        writer.writerow(("onset_s", "offset_s", "pitch", "velocity"))
        for start, end, pitch, velocity in rows:
            writer.writerow((f"{start:.9f}", f"{end:.9f}", pitch, velocity))
