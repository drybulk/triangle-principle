"""Study 022 reference implementation: triangle inference with finite edge persistence (TTL).

Standard library only. When ttl is None, this reduces identically to studies/021/local.py
(and to g3.py when rule == 5).
"""


def step(age, active, incoming=(), ttl=None, rule=5):
    """One synchronous update with finite edge persistence.

    Args:
        age: dict mapping stored edge (a, b) -> remaining ticks (>= 1) or None if eternal.
        active: set of edges active at the end of the previous tick.
        incoming: iterable of observed edges arriving at the end of this tick.
        ttl: int >= 1 (ticks an edge survives without reactivation) or None (eternal).
        rule: bitmask of allowed premise states (1=10, 2=01, 4=11; 5=G3, 3=XOR).

    Returns:
        (new_age, new_active)
    """
    if ttl is not None and ttl < 1:
        raise ValueError("ttl must be >= 1 or None")

    stored = set(age.keys())
    outgoing = {}
    for b, c in stored:
        outgoing.setdefault(b, set()).add(c)

    following = set(incoming)
    for a, b in stored:
        first = (a, b) in active
        for c in outgoing.get(b, ()):
            if a == c:
                continue
            second = (b, c) in active
            bit = ((0, 2), (1, 4))[first][second]
            if rule & bit:
                following.add((a, c))

    if ttl is None:
        new_age = dict(age)
        for edge in following:
            new_age[edge] = None
    else:
        new_age = {edge: rem - 1 for edge, rem in age.items() if rem > 1}
        for edge in following:
            new_age[edge] = ttl

    return new_age, following


def verify_three_node_mutual_dependence():
    """Minimal proof that finite TTL breaks Study 20's no-input decoupling theorem.

    Under pure G3 (rule=5) with ttl=1, a directed 3-cycle flips direction forever
    without saturating (|G|=3 < 6). Muting any single origin for one tick kills all three.
    """
    cycle = {("a", "b"), ("b", "c"), ("c", "a")}
    age = {e: 1 for e in cycle}
    active = set(cycle)

    # 1. Unperturbed: period-2 non-saturated eternal oscillation
    a1, f1 = step(age, active, (), ttl=1, rule=5)
    a2, f2 = step(a1, f1, (), ttl=1, rule=5)
    assert len(a1) == 3 and len(a2) == 3
    assert a2 == age and f2 == active

    # 2. Muting any single origin at t=0 causes total extinction by t=3
    for muted in ("a", "b", "c"):
        cur_age = dict(age)
        cur_act = {e for e in active if e[0] != muted}
        for _ in range(3):
            cur_age, cur_act = step(cur_age, cur_act, (), ttl=1, rule=5)
        assert not cur_age and not cur_act, f"muting {muted} did not extinguish cycle"


if __name__ == "__main__":
    verify_three_node_mutual_dependence()
    print("OK: 3-node G3 (ttl=1) mutual-dependence witness verified.")
