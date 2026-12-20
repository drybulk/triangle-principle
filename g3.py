"""G3 v1.0. A graph and its active subset, both sets of ordered pairs."""


def step(stored, active, incoming=()):
    """One synchronous update. Inputs arrive at the end of the update."""
    outgoing = {}
    for b, c in stored:
        outgoing.setdefault(b, set()).add(c)
    following = {(a, c) for a, b in active for c in outgoing.get(b, ())
                 if a != c}
    following.update(incoming)
    return stored | following, following
