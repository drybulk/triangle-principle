from scan import *


def reach(d):
    # Boolean reachability excluding diagonal
    R = {}
    for _, _, L in play(d):
        for x, y in L:
            R.setdefault(x, set()).add(y)
    for m in sorted(R):
        for x in R:
            if m in R[x]:
                R[x].update(R[m])
    return sum(len(dest - {x}) for x, dest in R.items())


if __name__ == "__main__":
    expected = [reach(d) for d in SONGS]
    print("ceiling", sum(expected))
    for k, r in itertools.product([4, 8], range(1, 8)):
        with (HERE / f"songs-{k}-{r}.csv").open() as f:
            sizes = [int(x["final"]) for x in csv.DictReader(f)]
        assert all(x <= y for x, y in zip(sizes, expected))
        print(
            k,
            r,
            sum(x == y for x, y in zip(sizes, expected)),
            sum(y - x for x, y in zip(sizes, expected)),
        )
