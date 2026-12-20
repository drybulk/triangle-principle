from transfer import *


def show(rate, delay):
    d, nxt = SONGS[:2]
    v = sorted(set(itertools.chain.from_iterable(d["seq"] + nxt["seq"])) - {"rest"})
    ids = {x: i for i, x in enumerate(v)}
    state = ((0,) * len(v),) * 2
    held = ()
    for j, t, obs in play(d, rate):
        L = encode_obs(obs, ids)
        if j == delay:
            print("delay", j, t, sorted(obs))
            held = L
            L = ()
        elif held:
            assert t == 0
            L, held = held, ()
        state = advance(state, 3, L)
    S, h = orbit(state, 3)
    print("stored", size(S[0][0]), "active", [size(s[1]) for s in S], len(v), h)
    for j, t, obs in play(nxt, rate):
        if j > 5:
            break
        if obs:
            print("input", j, sorted(obs))
        x, z = ids["G#"], ids["B"]
        for g, f in S:
            if j == 5:
                print(
                    "possible",
                    [
                        (v[b], int(f[x] >> b & 1), int(f[b] >> z & 1))
                        for b in bits(g[x])
                        if g[b] >> z & 1
                    ],
                )
        S = [advance(s, 3, encode_obs(obs, ids)) for s in S]
        print(j, [(g[x] >> z & 1) for g, f in S])


if __name__ == "__main__":
    show(4, None)
    show(4, 16)
