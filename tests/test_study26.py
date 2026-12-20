"""Check feedback eligibility against the graph *before* the tick."""
from importlib import import_module
import unittest

ref = import_module('studies.026.reference26')


class Study26(unittest.TestCase):
    def test_two_paths_to_one_new_edge(self):
        # A simultaneous observation neither pre-stores the conclusion nor
        # privileges one path. Using one mutable G here loses a second read.
        age = dict.fromkeys(('ab','ac','bd','cd'),1)
        f = {'ab','ac'}
        age = {tuple(e): t for e,t in age.items()}
        f = {tuple(e) for e in f}
        obs = {('a','d'),('a','b')}
        w = {('a','b','d'),('a','c','d')}
        g,h,paths = ref.step(age,f,obs,3,5,'both','ignite')
        self.assertEqual(paths,w)
        self.assertEqual(h,obs | {('b','d'),('c','d')})
        self.assertEqual(g,dict.fromkeys(age.keys()|obs,3))
        g,h,paths = ref.step(age,f,obs,3,5,'active','suppress')
        self.assertEqual(paths,w)
        self.assertEqual(h,{('a','d')})
        self.assertEqual(g,{('a','d'):3})

    def test_last_lifetime_is_not_novel(self):
        ab,bc,ac = ('a','b'),('b','c'),('a','c')
        age = dict.fromkeys([ab,bc,ac],1)
        for fb in ref.FEEDBACK:
            g,h,w = ref.step(age,{ab},{ab},4,5,'both',fb)
            self.assertEqual((g,h,w),(dict.fromkeys(age,4),{ab,ac},{('a','b','c')}))
        # An edge may expire and become newly inserted again.
        g,h,_ = ref.step(age,set(),{ab,bc},4,5,'active','ignite')
        self.assertNotIn(ac,g)
        g,h,_ = ref.step(g,h,(),4,5,'active','suppress')
        self.assertEqual(h,{ac})
        self.assertEqual(g[ac],4)

    def test_mixed_novel_and_old_paths(self):
        ab,bc,bd,ac,ad = ('a','b'),('b','c'),('b','d'),('a','c'),('a','d')
        age = dict.fromkeys([ab,bc,bd,ac],1)
        obs = {ab,bc,bd}
        g,h,w = ref.step(age,{ab},obs,2,5,'both','suppress')
        self.assertEqual(h,{ac,ad,bc})
        self.assertEqual(g,dict.fromkeys(age.keys()|{ad},2))
        self.assertEqual(w,{('a','b','c'),('a','b','d')})
        self.assertEqual(ref.step(age,{ab},(),2,5,'active','ignite')[1],{ac,ad,bd})

    def test_rule_six_ignition_has_no_eligible_second_edge(self):
        age,f = {},set()
        song = next(s for s in ref.SONGS if s['id']==60)
        for _,_,obs in ref.play(song,4):
            original = ref.previous.step(age,f,obs,3,6,'both','base')
            result = ref.step(age,f,obs,3,6,'both','ignite')
            self.assertEqual(result,original)
            age,f,_ = result

    def test_songs_12_and_38(self):
        for k in (10,12):
            self.assertEqual(ref.trial((8,3,k,'both','ignite',12)),
                             (529,4,2,529,529,300,495,1,2,2))
        for k in (6,8):
            self.assertEqual(ref.trial((4,5,k,'active','suppress',38)),
                             (600,0,1,529,529,529,529,1,1,1))

    def test_song_43_fixed_orbit_has_no_novel_witness(self):
        _,onset,cycle = ref.score_cycle((4,3,4,'active','ignite',43))
        self.assertEqual((onset,len(cycle)),(4,3))
        self.assertEqual(ref.previous.period([w for _,_,w in cycle]),3)
        edges = set(cycle[0][0])
        self.assertEqual(len(edges),457)
        for i,(g,f,w) in enumerate(cycle):
            self.assertEqual(set(g),edges)
            self.assertTrue(all((a,c) in edges for a,b,c in w))
            _,h,paths = ref.previous.step(dict.fromkeys(g,4),f,(),4,3,'active','base')
            self.assertEqual(paths,w)
            self.assertEqual(h,cycle[(i+1)%3][1])
