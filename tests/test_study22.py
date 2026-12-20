"""Study 022. Run studies/022/infinite.py separately for the full score audit."""

from importlib import import_module
from itertools import islice
import unittest

import g3
from score import SONGS, play

step = import_module("studies.022.ttl").step
local = import_module("studies.021.local")


def orbit(age, active, ttl, rule=5):
    """Return onset and one exact period, counting the supplied state as t=0."""
    seen = {}
    path = []
    for t in range(256):
        key = frozenset(age.items()), frozenset(active)
        if key in seen:
            first = seen[key]
            return first, path[first:]
        seen[key] = t
        path.append((age, active))
        age, active = step(age, active, ttl=ttl, rule=rule)
    raise AssertionError("No exact recurrence within the test budget")


def after_score(number, ttl, rate=4, rule=5):
    age, active = {}, set()
    song = next(s for s in SONGS if s["id"] == number)
    for _, _, inputs in play(song, rate):
        age, active = step(age, active, inputs, ttl, rule)
    return orbit(age, active, ttl, rule)


class Study22(unittest.TestCase):
    def test_infinite_prefix(self):
        for rule in range(1, 8):
            age, active = {}, set()
            for _, _, edges in islice(play(SONGS[0], 4), 20):
                obs = set(edges)
                expected = local.step(set(age), active, obs, rule)
                if rule == 5:
                    self.assertEqual(expected, g3.step(set(age), active, obs))
                age, active = step(age, active, obs, None, rule)
                self.assertEqual(
                    (age, active), (dict.fromkeys(expected[0]), expected[1])
                )

    def test_expiry_and_refresh(self):
        ab, bc, ac = ("a", "b"), ("b", "c"), ("a", "c")
        self.assertEqual(
            step({ab: 1, bc: 1}, {ab}, {bc}, 2), ({bc: 2, ac: 2}, {bc, ac})
        )
        with self.assertRaises(ValueError):
            step({}, set(), ttl=0)

    def test_three_node_cycle(self):
        edges = {("a", "b"), ("b", "c"), ("c", "a")}
        reverse = {(b, a) for a, b in edges}
        first, states = orbit(dict.fromkeys(edges, 1), edges, 1)
        self.assertEqual(first, 0)
        self.assertEqual(states, [(dict.fromkeys(e, 1), e) for e in (edges, reverse)])
        for age, active in states:
            for x in "abc":
                cut = {e for e in active if e[0] != x}
                self.assertEqual(orbit(age, cut, 1), (3, [({}, set())]))

    def test_g3_mute_each_origin_in_each_phase(self):
        for song, ttl, onset, period, stored, firing, core, other in (
            (46, 4, 4, 1, 32, 32, {"A", "AA", "c#"}, {"B", "e"}),
            (21, 5, 4, 2, 21, 19, {"A", "G#", "c"}, set()),
            (21, 6, 6, 2, 29, 28, {"A", "G#", "c"}, {"F#"}),
            (29, 5, 5, 1, 53, 53, {"d", "f#", "g"}, {"a"}),
        ):
            first, states = after_score(song, ttl)
            self.assertEqual((first, len(states)), (onset, period))
            for phase, (age, active) in enumerate(states):
                origins = {a for a, b in active}
                self.assertEqual(origins, core | other)
                self.assertEqual((len(age), len(active)), (stored, firing))
                for x in origins:
                    with self.subTest(song=song, ttl=ttl, phase=phase, muted=x):
                        cut = {e for e in active if e[0] != x}
                        start, tail = orbit(age, cut, ttl)
                        if x in core:
                            self.assertEqual(tail, [({}, set())])
                            if song == 46 and x == "A":
                                self.assertEqual(start, 13)
                                a, f = age, cut
                                for t in range(1, 14):
                                    a, f = step(a, f, ttl=ttl)
                                    self.assertEqual(bool(f), t < 10)
                                    self.assertEqual(bool(a), t < 13)
                        else:
                            for g, f in tail:
                                self.assertEqual({a for a, b in f}, origins - {x})
                                self.assertEqual({a for a, b in g}, origins - {x})

    def test_xor_55(self):
        first, states = after_score(55, 6, rate=8, rule=3)
        self.assertEqual(first, 6)
        self.assertEqual([len(f) for g, f in states], [92, 108, 52])
        stored = set(states[0][0])
        self.assertEqual(len(stored), 120)
        self.assertTrue(all(set(g) == stored for g, f in states))

    def test_five_cycle_refutes_universal_triple(self):
        # Algebraic test fixture. A permutation squares at each TTL=1 tick.
        edges = {(i,(i+1)%5) for i in range(5)}
        start, states = orbit(dict.fromkeys(edges,1), edges, 1)
        self.assertEqual((start,len(states)), (0,4))
        for age, active in states:
            for i in range(5):
                _, tail = orbit(age, {e for e in active if e[0]!=i}, 1)
                self.assertEqual(tail,[({},set())])

    def test_one_premise_changes_phase(self):
        age, f = after_score(46,4)[1][0]
        start, states = orbit(age, f-{('A','AA')}, 4)
        self.assertEqual(start,1)
        self.assertEqual([f-h for g,h in states],[{('A','c#')},{('A','AA')}])
        self.assertTrue(all(g.keys()==age.keys() for g,h in states))

    def test_period_without_expiration(self):
        _, states = after_score(55,6,8,3)
        g,h = states[0]
        start, tail = orbit(dict.fromkeys(g),h,None,3)
        self.assertEqual(start,0)
        self.assertEqual([(set(a),b) for a,b in states],[(set(a),b) for a,b in tail])

    def test_xor_55_switch_at_silence(self):
        song = next(d for d in SONGS if d['id']==55)
        age,f = {},set()
        for _,_,obs in play(song,8):
            age,f = step(age,f,obs,6,3)
        _, eternal = orbit(dict.fromkeys(age),f,None,3)
        self.assertEqual([(len(g),len(h)) for g,h in eternal],[(122,92),(122,114),(122,55)])
        for _ in range(5):
            age,f = step(age,f,(),6,3)
        g,h = step(age,f,(),6,3)
        p,q = ('F#','BB'),('cc#','b')
        self.assertEqual(age.keys()-g.keys(),{p,q})
        for keep,counts in [(set(),[92,108,52]),({p},[92,112,52]),
                            ({q},[92,111,55]),({p,q},[92,114,55])]:
            start,cycle = orbit(dict.fromkeys(g.keys()|keep),h,None,3)
            self.assertEqual(start,0)
            self.assertEqual([len(b) for a,b in cycle],counts)
            self.assertTrue(all(a.keys()==g.keys()|keep for a,b in cycle))
