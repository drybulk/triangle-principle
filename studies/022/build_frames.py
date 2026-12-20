"""Recreate the finite-persistence study's two post-score listening scenes."""
import argparse
import json
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from score import SONGS, play
from ttl import step


def silent_cycle(state, ttl, rule):
    """Cycle detection uses all remaining lifetimes, not just edge counts."""
    seen, path = {}, []
    while True:
        age, active = state
        key = frozenset(age.items()), frozenset(active)
        if key in seen:
            return path, seen[key]
        seen[key] = len(path)
        path.append(state)
        state = step(age, active, (), ttl, rule)


def snapshot(tick, state, previous):
    age, active = state
    g = sorted(age)
    return dict(tick=tick, g=g, f=sorted(active), age=[age[e] for e in g],
                born=sorted(age.keys() - previous[0].keys()))


def scene(number, rate, ttl, rule):
    song = next(d for d in SONGS if d["id"] == number)
    state = {}, set()
    notes = [song["seq"][0]]
    for tick, row, incoming in play(song, rate):
        notes.append(song["seq"][row-1] if row else notes[-1])
        state = step(*state, incoming, ttl, rule)
    path, onset = silent_cycle(state, ttl, rule)
    cycle = path[onset:]
    age, active = cycle[0]
    result = dict(notes=notes[-1], score=notes[-(4*rate+1):],
                  names=sorted({p for edge in age for p in edge}),
                  rate=rate, ttl=ttl, rule=rule, onset=onset, end=tick)
    if number == 46:
        assert onset == 4 and len(cycle) == 1 and len(age) == len(active) == 32
        assert {x for x, y in active} == {"A", "AA", "B", "c#", "e"}
        for label in ("live", "A", "B"):
            # Keep all ages identical. Mute only the chosen origin at tick zero.
            start = age, {edge for edge in active if edge[0] != label}
            branch, stop = silent_cycle(start, ttl, rule)
            assert len(branch) == stop + 1
            assert stop == {"live": 0, "A": 13, "B": 4}[label]
            branch.extend([branch[-1]] * (14 - len(branch)))
            result[label] = [snapshot(i, s, branch[i-1] if i else cycle[0])
                             for i, s in enumerate(branch)]
        assert not result["A"][10]["f"] and not result["A"][13]["g"]
        assert len(result["B"][4]["f"]) == len(result["B"][4]["g"]) == 25
    else:
        assert onset == 6 and len(cycle) == 3
        assert [len(f) for g, f in cycle] == [92, 108, 52]
        assert all(g.keys() == age.keys() for g, f in cycle) and len(age) == 120
        assert step(*cycle[-1], (), ttl, rule) == cycle[0]
        result["live"] = [snapshot(i, s, cycle[i-1]) for i, s in enumerate(cycle)]
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--html", type=Path, help="Also replace the inline frames in this HTML file")
    args = parser.parse_args()
    scenes = {"46": scene(46, 4, 4, 5), "55": scene(55, 8, 6, 3)}
    payload = json.dumps(scenes, separators=(",", ":"))
    (HERE / "frames.json").write_text(payload + "\n", encoding="utf-8")
    if args.html:
        html = args.html.read_text(encoding="utf-8")
        tag = '<script type="application/json" id="frames">'
        if html.count(tag) != 1:
            parser.error("Expected a single frames script element.")
        start = html.index(tag) + len(tag)
        end = html.index("</script>", start)
        args.html.write_text(html[:start] + payload + "\n" + html[end:], encoding="utf-8")


if __name__ == "__main__":
    main()
