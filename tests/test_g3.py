"""Check independent representations against G3 at every written-time update."""
from importlib import import_module
from itertools import chain
import unittest

from g3 import step
from score import SONGS, play
from studio import build_trace

study = import_module("studies.020.run")


class TestG3(unittest.TestCase):
    def test_all_chorales_against_bitsets(self):
        self.assertEqual({piece["id"] for piece in SONGS}, set(range(1, 61)))
        updates = 0
        for piece in SONGS:
            names = sorted(set(chain.from_iterable(piece["seq"])) - {"rest"})
            ids = {pitch: i for i, pitch in enumerate(names)}
            encoded = ((0,) * len(names),) * 2
            stored, active = set(), set()
            for tick, row, incoming in play(piece, rate=4):
                stored, active = step(stored, active, incoming)
                encoded = study.advance(encoded, study.encode(incoming, ids))
                context = f"song {piece['id']}, tick {tick}, row {row}"
                self.assertEqual(encoded[0], study.encode(stored, ids), context)
                self.assertEqual(encoded[1], study.encode(active, ids), context)
                updates += 1
        self.assertEqual(updates, 11638)

    def test_chorale_48_single_omission(self):
        self.check_replay(48, "A", "AA", "B", was_stored=True)

    def test_chorale_53_single_omission(self):
        frames = self.check_replay(53, "cc", "a", "dd", was_stored=False)
        self.assertEqual(frames[23]["live"]["g"], frames[23]["cut"]["g"])
        self.assertEqual(frames[23]["live"]["f"] - frames[23]["cut"]["f"], {("a", "dd")})
        self.assertEqual(frames[28]["live"], frames[28]["cut"])

    def check_replay(self, number, source, middle, target, was_stored):
        piece = next(s for s in SONGS if s["id"] == number)
        frames = build_trace.build(number)
        score = chain([(0, 1, set())], play(piece, rate=4))
        states = {"live": (set(), set()), "cut": (set(), set())}
        for frame, (tick, row, incoming) in zip(frames, score, strict=True):
            if row:
                notes = piece["seq"][row - 1]
            self.assertEqual((frame["tick"], frame["row"], frame["input"], frame["notes"]),
                             (tick, row, incoming, notes))
            for name, (stored, active) in states.items():
                new_stored, new_active = step(stored, active, incoming)
                if tick == 22 and name == "cut":
                    # Dropping the conclusion once is equivalent to skipping one
                    # triangle only when there is exactly one witness and no input.
                    edge = (source, target)
                    self.assertEqual(edge in stored, was_stored)
                    self.assertNotIn(edge, incoming)
                    witnesses = {b for a, b in active if a == source and (b, target) in stored}
                    self.assertEqual(witnesses, {middle})
                    self.assertIn(edge, new_active)
                    new_active = new_active - {edge}
                    if not was_stored:
                        new_stored = new_stored - {edge}
                states[name] = new_stored, new_active
                expected = {"g": new_stored, "f": new_active, "born": new_stored - stored}
                self.assertEqual(frame[name], expected, f"song {number}, {name} at tick {tick}")
        return frames


if __name__ == "__main__":
    unittest.main()
