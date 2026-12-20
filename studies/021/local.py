"""Seven memoryless local rules. Bits are 1 for 10, 2 for 01 and 4 for 11."""


def step(g, f, incoming, rule):
    out = {}
    for b, c in g:
        out.setdefault(b, set()).add(c)
    following = set(incoming)
    for a, b in g:
        for c in out.get(b, ()):
            if a == c:
                continue
            first, second = (a, b) in f, (b, c) in f
            bit = ((0, 2), (1, 4))[first][second]
            if rule & bit:
                following.add((a, c))
    return g | following, following
