"""Confluence affects eligibility, not the set of ordinary witnesses."""
from importlib import import_module
from itertools import islice, product
import unittest

ref = import_module('studies.027.reference27')
prior = import_module('studies.026.reference26')


class Study27(unittest.TestCase):
    def test_gate_separates_multiple_and_single_conclusions(self):
        # The two groups share ab. Observation of ad does not change novelty.
        ab, ac, bd, cd, be, ad, ae = map(tuple, ('ab','ac','bd','cd','be','ad','ae'))
        age = dict.fromkeys((ab,ac,bd,cd,be),1)
        ordinary = {ad,ae}
        for gate, extra in [('single',{be}), ('multi',{bd,cd}), ('all',{be,bd,cd})]:
            a,h,w = ref.step(age,{ab,ac},{ad},3,5,'both','ignite',gate)
            self.assertEqual(h,ordinary | extra)
            self.assertEqual(w,{('a','b','d'),('a','c','d'),('a','b','e')})
            self.assertEqual(a,dict.fromkeys(age.keys()|ordinary,3))
            for fb in ('suppress','protect'):
                _,f,_=ref.step(age,{ab,ac},age,3,5,'active',fb,gate)
                blocked = extra | {ab} | ({ac} if gate != 'single' else set())
                self.assertEqual(f,ordinary | (age.keys()-blocked if fb=='suppress' else age.keys()))

    def test_only_admissible_paths_count(self):
        ab, ac, bd, cd, ad = map(tuple, ('ab','ac','bd','cd','ad'))
        age = dict.fromkeys((ab,ac,bd,cd),1)
        # Both premises active on the route through c, so XOR excludes it.
        for gate, expected in [('single',{ad,bd}),('multi',{ad})]:
            _,h,w=ref.step(age,{ab,ac,cd},(),2,3,'active','ignite',gate)
            self.assertEqual(w,{('a','b','d')})
            self.assertEqual(h,expected)

    def test_reactivation_is_never_novel(self):
        age = dict.fromkeys(map(tuple, ('ab','ac','bd','cd','ad')),1)
        for fb,gate in product(ref.FEEDBACK,ref.GATES):
            _,h,w=ref.step(age,{('a','b'),('a','c')},{('a','b')},3,5,'active',fb,gate)
            self.assertEqual(len(w),2)
            self.assertEqual(h,{('a','d'),('a','b')})

    def test_all_agrees_with_26(self):
        for rule,fb,mode in product((3,5,6),ref.FEEDBACK,('active','both')):
            a,f={},set()
            for _,_,obs in islice(ref.play(ref.SONGS[37],4),36):
                args=(a,f,obs,5,rule,mode,fb)
                res=ref.step(*args,'all')
                self.assertEqual(res,prior.step(*args))
                a,f,_=res

    def test_song38_one_step_from_common_state(self):
        a,f={},set()
        for t,_,obs in ref.play(ref.SONGS[37],4):
            a,f,_=ref.step(a,f,obs,5,3,'active','suppress','all')
        self.assertEqual(t,152)
        for _ in range(4):
            a,f,_=ref.step(a,f,(),5,3,'active','suppress','all')
        single={('e-','c')}
        multi={('AA-','GG'),('FF','GG')}
        for gate,expected in [('single',single),('multi',multi),('all',single|multi)]:
            _,h,w=ref.step(a,f,(),5,3,'active','suppress',gate)
            self.assertEqual({(x,z) for x,_,z in w}-h,expected)
            self.assertIn(('BB-','GG'),h)

    def test_song38_from_score(self):
        for gate,expected in [('single',(10,2,70)), ('multi',(19,1,0)), ('all',(19,6,56))]:
            result=ref.trial((4,3,5,'active','suppress',38,gate))
            self.assertEqual((result[1],result[-1],result[3]),expected)


    def test_ignition_same_period_different_orbits(self):
        def orbit(song,gate):
            _,_,cycle=ref.score_cycle((8,3,6,'active','ignite',song,gate))
            return {(frozenset(g),frozenset(f),frozenset(w)) for g,f,w in cycle}

        both,one,many=(orbit(11,gate) for gate in ref.GATES)
        self.assertEqual(one,both)
        self.assertEqual(len(both),3)
        self.assertEqual(len(many),3)
        g=next(iter(both))[0]
        h=next(iter(many))[0]
        self.assertEqual((len(g),len(h),len(g^h)),(84,88,10))
        self.assertEqual({a for a,f,w in both},{g})
        self.assertEqual({a for a,f,w in many},{h})

    def test_song18_multi_only_enters_period_three(self):
        for gate,expected in [('single',(575,2)), ('multi',(98,3)), ('all',(600,2))]:
            result=ref.trial((8,3,6,'active','ignite',18,gate))
            self.assertEqual((result[3],result[-1]),expected)
            self.assertEqual(result[7],1)
