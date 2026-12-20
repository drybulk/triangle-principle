"""Check the source blobs and both derived arrays without changing the fixtures."""
from fractions import Fraction
from pathlib import Path
import hashlib
import json
import re
import sys
import urllib.request

ROOT = Path(__file__).resolve().parent


def extract(text):
    end = [Fraction(0)] * 4
    now = Fraction(0)
    pitches = [None] * 4
    sequence, starts = [], []
    for line in text.splitlines():
        if not line or line[0] in "!*=":
            continue
        fields = line.split("\t")
        assert len(fields) == 4
        for i, token in enumerate(fields):
            if token == ".":
                assert end[i] > now
                continue
            assert end[i] == now
            number, dots = re.search(r"(\d+)(\.*)", token).groups()
            end[i] += Fraction(4, int(number)) * (2 - Fraction(1, 2**len(dots)))
            pitches[i] = ("rest" if "r" in token else
                          re.search("[a-gA-G]+[#-]*", token)[0])
        if not sequence or pitches != sequence[-1]:
            sequence.append(pitches.copy())
            starts.append(str(now))
        now = min(end)
    return sequence, starts


if __name__ == "__main__":
    songs = json.loads((ROOT / "notes.json").read_text(encoding="utf8"))
    starts = json.loads((ROOT / "starts.json").read_text(encoding="utf8"))
    for d in songs:
        if len(sys.argv) > 1:
            raw = (Path(sys.argv[1]) / d["source"]).read_bytes()
        else:
            url = "https://raw.githubusercontent.com/craigsapp/bach-370-chorales/master/"
            raw = urllib.request.urlopen(url + d["source"], timeout=30).read()
        blob = b"blob " + str(len(raw)).encode() + b"\0" + raw
        assert hashlib.sha1(blob).hexdigest() == d["sha"], d["source"]
        assert extract(raw.decode()) == (d["seq"], starts[str(d["id"])]), d["source"]
    print(len(songs), "source files, pitches and onsets match")
