"""Chorale 53, selective omission at tick 22, and active-only vs stored consequences."""
from run import SONGS, play
from g3 import step


def simulate(mode):
    g, f = set(), set()
    trace = []
    for j, _, edges in play(SONGS[52], 4):
        before, active = g, f
        g, f = step(g, f, edges)
        if j == 22:
            assert ("cc", "dd") in g - before - edges
            assert {b for a,b in active if a == "cc" and (b,"dd") in before} == {"a"}
            if mode in ("omit", "stored"):
                f.remove(("cc","dd"))
            if mode == "omit":
                g.remove(("cc","dd"))
        if j == 23:
            assert ("cc","dd") in g
            if mode == "omit":
                assert {b for a,b in active if a == "cc" and (b,"dd") in before} == {"g"}
            if mode == "block_read":
                assert {b for a,b in active if a == "a" and (b,"dd") in before} == {"cc"}
                f.remove(("a","dd"))
        trace.append((g,f))
    return trace


if __name__ == "__main__":
    full, omit, stored, block = map(simulate, ("live", "omit", "stored", "block_read"))
    assert full[22:]==stored[22:]
    assert omit[22:]==block[22:]
    assert all(full[j][0]==omit[j][0] for j in range(22,len(full)))
    assert [i+1 for i,(a,b) in enumerate(zip(full,omit)) if a!=b]==list(range(22,28))
    for t in range(21,29):
        print(t, "missing stored", sorted(full[t-1][0]-omit[t-1][0]),
              "missing active", sorted(full[t-1][1]-omit[t-1][1]))
