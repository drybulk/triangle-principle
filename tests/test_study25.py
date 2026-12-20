"""Study 025. Gate 5 uses ordered witness sets, not activity or witness counts."""
from importlib import import_module
import unittest

ref = import_module('studies.025.reference25')
prior = import_module('studies.024.reference24')


class Study25(unittest.TestCase):
    def test_ignite_and_suppress(self):
        ab, bc, ac, xy = ('a','b'), ('b','c'), ('a','c'), ('x','y')
        age = dict.fromkeys([ab,bc,xy],1)
        active = {ab,xy}
        def update(fb, obs=(), mode='active'):
            return ref.step(age,active,obs,3,5,mode,fb)
        g,f,w = update('ignite')
        self.assertEqual(w,{('a','b','c')})
        self.assertEqual(f,{bc,ac})
        self.assertEqual(g,{bc:3,ac:3})
        self.assertEqual(update('ignite',mode='both')[0],{ab:3,bc:3,ac:3})
        self.assertEqual(update('suppress',active|{bc})[1],{xy,ac})
        self.assertEqual(update('active_only',active|{bc})[1],{xy,ac,bc})
        self.assertEqual(update('protect',active|{bc})[1],{xy,ac,ab,bc})

    def test_base_matches_study24(self):
        for r in (3,5,6):
            for mode in ('active','both'):
                age,f = {},set()
                for _,_,obs in ref.play(ref.SONGS[59],4):
                    expected = prior.step(age,f,obs,5,r,mode)
                    age,f,w = ref.step(age,f,obs,5,r,mode,'base')
                    self.assertEqual((age,f),expected[:2])
                    self.assertEqual({e for a,b,c in w for e in ((a,b),(b,c))},expected[2])

    def test_song60_ignition_doubles_period(self):
        _,start,cycle = ref.score_cycle((4,3,3,'both','ignite',60))
        self.assertEqual((start,len(cycle)),(3,4))
        self.assertEqual([len(f) for g,f,w in cycle],[25,28,27,30])
        self.assertEqual([len(w) for g,f,w in cycle],[90,77,92,75])
        self.assertTrue(all(g.keys()==cycle[0][0].keys() and len(g)==45 for g,_,_ in cycle))
        delta = {('e','f#','g'), ('e','g','f#')}
        for i,(g,f,w) in enumerate(cycle):
            self.assertEqual(w ^ cycle[(i+2)%4][2],delta)
            for a,b,c in delta:
                x,y = (a,b) in f, (b,c) in f
                self.assertEqual((x,y),(i>=2,i%2==1))
                self.assertEqual((a,c) in cycle[(i+1)%4][1],x ^ y)
                self.assertFalse(any(p==b and r==c for p,q,r in w))
                if not y:
                    self.assertIn(('G#',b,c),w)

    def test_song36_witness_counts_hide_six_phases(self):
        _,_,cycle = ref.score_cycle((4,3,4,'both','suppress',36))
        self.assertEqual(len(cycle),6)
        self.assertEqual([len(w) for g,f,w in cycle],[13,10]*3)
        self.assertEqual(ref.period([w for g,f,w in cycle]),6)
        self.assertEqual(ref.period([g.keys() for g,f,w in cycle]),1)

    def test_song55_prior_positive_control(self):
        self.assertEqual(ref.trial((8,3,6,'active','base',55))[-1],3)
