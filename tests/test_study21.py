import unittest, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "studies" / "021"))
from scan import frames, SONGS, play, bits
from local import step
from g3 import step as g3_step
from thirty import check


class LocalRules(unittest.TestCase):
    def test_seven(self):
        for r in range(1, 8):
            d = SONGS[0]
            g = set()
            f = set()
            for (j, t, v, L, (G, F)), (_, _, obs) in zip(
                frames(d, r, 4), play(d, 4), strict=True
            ):
                if r == 5:
                    self.assertEqual(step(g, f, obs, r), g3_step(g, f, obs))
                if r == 3:
                    self.assertEqual(step(g, f, obs, r), step(g, g - f, obs, r))
                g, f = step(g, f, obs, r)
                for true, stored in ((g, G), (f, F)):
                    self.assertEqual(
                        true,
                        {
                            (v[i], v[k])
                            for i, row in enumerate(stored)
                            for k in bits(row)
                        },
                    )

    def test_transfer(self):
        copies = []
        for delay in [False, True]:
            g = set()
            f = set()
            for j, t, L in play(SONGS[0]):
                if delay and j == 16:
                    pending = L
                    L = set()
                elif delay and j == 17:
                    self.assertEqual(t, 0)
                    L = pending
                g, f = step(g, f, L, 3)
            g, f = step(g, f, set(), 3)
            self.assertEqual(len(g), 420)
            copies.append(g)
            self.assertEqual(step(*step(g, f, set(), 3), set(), 3), (g, f))
            for phase in range(2):
                h, p = g, f
                for j, t, L in play(SONGS[1]):
                    h, p = step(h, p, L, 3)
                    if j == 4:
                        self.assertNotIn(("G#", "B"), h)
                        self.assertEqual(
                            {b for a, b in h if a == "G#" and (b, "B") in h}, {"F#"}
                        )
                        self.assertIn(("G#", "F#"), p)
                        self.assertEqual(("F#", "B") in p, not delay)
                    if j == 5:
                        self.assertEqual(("G#", "B") in h, delay)
                    if j == 6:
                        self.assertIn(("G#", "B"), h)
                        break
                g, f = step(g, f, set(), 3)
        self.assertEqual(*copies)

    def test_mutual(self):
        check(4)
        check(8)
