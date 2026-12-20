"""Check the pilot's independent witness-level implementation."""
from importlib import import_module
from itertools import islice
import unittest

from score import SONGS, play

ref = import_module("studies.024.reference24")
baseline = import_module("studies.022.ttl")


class Study24(unittest.TestCase):
    def test_all_witnesses_count_even_with_same_observation(self):
        # Two routes from a to d, plus a concurrent observation of a -> d.
        routes = {('a','b'), ('b','d'), ('a','c'), ('c','d')}
        state = dict.fromkeys(routes, 1)
        expected = dict.fromkeys(routes | {('a','d')}, 3)
        for rule, firing in [(3, {('a','b'),('c','d')}),
                             (5, {('a','b'),('a','c')}),
                             (6, {('b','d'),('c','d')})]:
            self.assertEqual(ref.step(state, firing, {('a','d')}, 3, rule, 'read'),
                             (expected, {('a','d')}, routes))

    def test_no_use_from_return_to_self(self):
        pair = {('a','b'), ('b','a')}
        for rule in (3, 5, 6):
            self.assertEqual(ref.step(dict.fromkeys(pair,1), {('a','b')}, (), 3, rule, 'both'),
                             ({}, set(), set()))

    def test_expiring_read_target_is_not_reinserted(self):
        ab, bc, ac = ('a','b'), ('b','c'), ('a','c')
        age = dict.fromkeys([ab, bc, ac], 1)
        for incoming in [(), {ac}]:
            self.assertEqual(ref.step(age, {ab}, incoming, 3, 5, 'read'),
                             ({ab:3, bc:3}, set(), {ab,bc}))
            self.assertEqual(ref.step(age, {ab}, incoming, 3, 5, 'active'),
                             ({ac:3}, {ac}, {ab,bc}))
            self.assertEqual(ref.step(age, {ab}, incoming, 3, 5, 'both'),
                             ({ab:3, bc:3, ac:3}, {ac}, {ab,bc}))

    def test_active_matches_previous_engine(self):
        for rule in (3, 5, 6):
            age, f = {}, set()
            for _, _, obs in islice(play(SONGS[0], 4), 40):
                expected = baseline.step(age, f, obs, 5, rule)
                age, f, _ = ref.step(age, f, obs, 5, rule, 'active')
                self.assertEqual((age, f), expected)

    def test_song_46_final_cycles(self):
        for mode, expected in [('active', (650,4,1,32,32,32,32)),
                               ('read',   (650,2,1,74,74,73,73)),
                               ('both',   (650,0,1,374,374,366,366))]:
            self.assertEqual(ref.trial((4, 5, 4, mode, 46)), expected)

    def test_song_19_long_period_has_short_components(self):
        from collections import Counter
        from math import lcm

        def period(values):
            n = len(values)
            return next(d for d in range(1,n+1)
                        if n % d == 0 and values[d:] == values[:-d])

        for k, steady, alternating in [(10, 271, 378), (12, 233, 416)]:
            _, _, cycle = ref.score_cycle((8, 3, k, 'read', 19))
            self.assertEqual(len(cycle), lcm(k+1, k+2))
            edges = set().union(*(g.keys() for g, f in cycle))
            gp = {e: period([e in g for g, f in cycle]) for e in edges}
            fp = {e: period([e in f for g, f in cycle]) for e in edges}
            long = {('G','F#'): k+1, ('c#','B'): k+2}
            self.assertEqual({e:p for e,p in gp.items() if p > 1}, long)
            self.assertEqual({e:p for e,p in fp.items() if p > 2}, long)
            self.assertEqual(Counter(fp.values()), {1:steady, 2:alternating, k+1:1, k+2:1})
            # Both edges are conclusions only. Rebirth opportunities differ.
            counts = {('G','F#'): (19 if k == 10 else 20, 4),
                      ('c#','B'): (11 if k == 10 else 9, 0)}
            for i, (g, f) in enumerate(cycle):
                _, _, read = ref.step(g, f, (), k, 3, 'read')
                self.assertTrue(read.isdisjoint(long))
                for (a, b), witnesses in counts.items():
                    n = sum((m, b) in g and (((a, m) in f) != ((m, b) in f))
                            for x, m in g if x == a)
                    self.assertEqual(n, witnesses[i % 2])

    def test_song_24_single_activation(self):
        edge = ('dd', 'ee')
        age, f, times = {}, set(), []
        for t, _, obs in play(SONGS[23], 4):
            old, before = age, f
            age, f = baseline.step(age, f, obs, 4, 5)
            if edge in f:
                times.append(t)
            if t in (69, 70):
                out = ('a' if t == 69 else 'g', 'ee')
                self.assertFalse(any(x == 'dd' for x, _ in before))
                self.assertNotIn(out, old)
                self.assertIn(out, f)
                cut = old.copy()
                del cut[edge]
                self.assertNotIn(out, baseline.step(cut, before, obs, 4, 5)[1])
            if t == 70:
                self.assertNotIn(edge, age)
        self.assertEqual(times, [66])
