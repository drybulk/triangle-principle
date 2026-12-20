"""Render the two timing histories and both phases of the study 21 transfer."""

from itertools import chain
import json
from pathlib import Path

from pair import SONGS, advance, encode_obs, orbit, play, size

RULE = 3
RATE = 4
FIRST, SECOND = SONGS[:2]
NAMES = sorted(set(chain.from_iterable(FIRST["seq"] + SECOND["seq"])) - {"rest"})
IDS = {name: i for i, name in enumerate(NAMES)}


def frame(song, tick, notes, incoming, state):
    g, f = state

    def status(a, b):
        bit = 1 << IDS[b]
        return 2 if f[IDS[a]] & bit else int(bool(g[IDS[a]] & bit))

    return dict(
        song=song["id"],
        tick=tick,
        notes=notes,
        input=sorted(incoming),
        g=size(g),
        f=size(f),
        ab=status("G#", "F#"),
        bc=status("F#", "B"),
        ac=status("G#", "B"),
    )


def perform(song, state, delay=False, until=None):
    notes = song["seq"][0]
    frames = [frame(song, 0, notes, (), state)]
    held = set()
    for tick, row, observed in play(song, RATE):
        if until is not None and tick > until:
            break
        if row:
            notes = song["seq"][row - 1]
        if delay and tick == 16:
            assert observed
            held, observed = observed, set()
        elif held:
            assert tick == 17 and row == 0 and not observed
            observed, held = held, set()
        state = advance(state, RULE, encode_obs(observed, IDS))
        frames.append(frame(song, tick, notes, observed, state))
    return frames, state


def build():
    runs = []
    stores = set()
    for delay in (0, 1):
        history, last = perform(FIRST, ((0,) * len(NAMES),) * 2, delay)
        cycle, onset = orbit(last, RULE)
        assert len(history) == 245 and onset == 1 and len(cycle) == 2
        for phase, start in enumerate(cycle):
            stores.add(start[0])
            probe, _ = perform(SECOND, start, until=12)
            assert len(probe) == 13 and probe[0]["g"] == 420
            assert (probe[4]["ab"], probe[4]["bc"], probe[4]["ac"]) == (2, 2 - delay, 0)
            assert probe[5]["ac"] == 2 * delay
            runs.append(dict(delay=delay, phase=phase, frames=history + probe))
    assert len(stores) == 1
    return dict(names=NAMES, runs=runs)


if __name__ == "__main__":
    payload = json.dumps(build(), separators=(",", ":"))
    Path(__file__).with_name("listen.js").write_text(
        "window.DEMO=" + payload + ";\n", encoding="utf-8", newline="\n"
    )
