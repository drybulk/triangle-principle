"""Collect counts with the denominator of each measure."""

from scan import *


def read(stem):
    with (HERE / (stem + ".csv")).open() as f:
        return list(csv.DictReader(f))


def summarize():
    with (HERE / "results.csv").open("w") as out:
        w = csv.writer(out, lineterminator="\n")
        w.writerow(
            "rate rule end_n full_fixed dead period2 stored pulse_n collapse timing_n changed_graph same_graph_other_cycle transfer_n disjoint robust_edge robust_songs".split()
        )
        for k, r in itertools.product((4, 8), range(1, 8)):
            suffix = f"-{k}-{r}"
            a, b, c = (read(x + suffix) for x in ("songs", "probe", "time"))
            assert len(a) == 60 and all(int(x["period"]) > 0 for x in a)
            stable = [x for x in c if x["quietG"] == "0" and x["quietOrbit"] == "1"]
            p = read("transfer" + suffix) if stable else []
            assert [(x["song"], x["tick"]) for x in stable] == [
                (x["song"], x["tick"]) for x in p
            ]
            w.writerow(
                [
                    k,
                    r,
                    len(a),
                    sum(x["always"] == x["final"] for x in a),
                    sum(x["ever"] == "0" for x in a),
                    sum(x["period"] == "2" for x in a),
                    sum(int(x["final"]) for x in a),
                    sum(int(x["sources"]) for x in b),
                    sum(int(x["collapse"]) for x in b),
                    len(c),
                    sum(int(x["quietG"]) for x in c),
                    len(stable),
                    len(p),
                    sum(bool(int(x["first_disjoint"])) for x in p),
                    sum(bool(x["edge"]) for x in p),
                    len({x["song"] for x in p if x["edge"]}),
                ]
            )


if __name__ == "__main__":
    summarize()
