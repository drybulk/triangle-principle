"""Observe existing 022.step during each score. All counters are external."""
import csv
import sys
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
from importlib import import_module
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from score import SONGS, play

step = import_module("studies.022.ttl").step
METRICS = """
ticks exposure miss_obs miss_infer miss_both refresh_obs refresh_infer refresh_both
new_paths old_paths unique_paths redundant_paths
trigger read read_new read_old idle_read essential essential_new silent_read
both only_read only_infer neither
closed closed_once closed_bridge closed_essential closed_new closed_silent closed_through closed_final_new
open open_once open_bridge open_essential open_new open_silent
distinct greater equal fewer single_birth single_bridge single_final_new
""".split()


def analyze(song, rule, k, detail=None):
    # Bit intersections recover ALL eligible intermediates for a conclusion.
    names = sorted(set().union(*map(set, song["seq"])) - {"rest"})
    bits = {v: 1 << i for i, v in enumerate(names)}
    counts = Counter()
    lives = {}
    totals = defaultdict(int)
    example = None
    births = Counter()
    only_active_once, bridges, final_new = set(),set(),set()

    def end(e, stop, group):
        nonlocal example
        born, again, idle, needed, fresh, silent, latest = lives.pop(e)
        counts[group] += 1
        if again:
            return
        counts[group+"_once"] += 1
        if group=='closed':
            only_active_once.add(e)
        if idle >= 2:
            counts[group+"_bridge"] += 1
            counts[group+"_essential"] += needed > 0
            counts[group+"_new"] += fresh > 0
            counts[group+"_silent"] += silent >= 2
            if group=="closed":
                bridges.add(e)
                if latest==stop:
                    final_new.add(e)
                counts['closed_through'] += idle == k-1
                counts['closed_final_new'] += latest == stop
            item = (group=="closed", silent>=2, fresh, needed, idle, -born, *e, stop)
            if example is None or item > example:
                example = item

    age, active = {}, set()
    outgoing = defaultdict(int)
    for tick, row, obs in play(song, 4):
        # 6 maps to 5 by reversing every directed edge, for measurement only.
        if rule == 5:
            nxt, fired = step(age,active,obs,k,rule)
        else:
            nxt0, fired0 = step({(b,a):v for (a,b),v in age.items()},
                                {(b,a) for a,b in active}, obs, k,rule)
            nxt = {(b,a):v for (a,b),v in nxt0.items()}
            fired = {(b,a) for a,b in fired0}
            obs = {(b,a) for a,b in obs}

        starts, ends, before = defaultdict(int), defaultdict(int), defaultdict(int)
        for a,b in age:
            ends[b] |= bits[a]
        for a,b in active:
            starts[a] |= bits[b]
            before[b] |= bits[a]
        conclusions, required, required_new = set(), set(), set()
        new_paths = old_paths = unique_paths = 0
        for e in fired:
            a,c = e
            mask = starts[a] & ends[c]
            if not mask:
                assert e in obs
                continue
            conclusions.add(e)
            if e in age:
                old_paths += mask.bit_count()
            else:
                new_paths += mask.bit_count()
            if mask.bit_count() == 1:
                unique_paths += 1
                if e not in obs:
                    premise = (names[mask.bit_length()-1], c)
                    required.add(premise)
                    if e not in age:
                        required_new.add(premise)
        counts['new_paths'] += new_paths
        counts['old_paths'] += old_paths
        counts['unique_paths'] += unique_paths
        counts['redundant_paths'] += new_paths + old_paths - unique_paths
        assert fired == conclusions | obs
        counts['exposure'] += len(age)
        counts['trigger'] += sum(bool(outgoing[b] & ~bits[a]) for a,b in active)
        read = read_new = read_old = idle_read = silent_read = both = by_path = 0
        for e, life in lives.items():
            b,c = e
            candidates = before[b] & ~bits[c]
            infer = e in conclusions
            if detail is not None:
                edge = e if rule==5 else (c,b)
                detail[edge].update(exposure=1, observed=e in obs, inferred=infer,
                                    read=bool(candidates), essential=e in required)
            if e in fired:
                life[1] += 1
            totals[e] += bool(candidates) - infer
            if candidates:
                read += 1
                by_path += candidates.bit_count()
                read_new += bool(candidates & ~ends[c])
                read_old += bool(candidates & ends[c])
                both += infer
                if e not in active:
                    life[3] += e in required
                    if e in required_new:
                        life[4] += 1
                        life[6] = tick
                    idle_read += 1
                    life[2] += 1
                    if not starts[b]:
                        silent_read += 1
                        life[5] += 1
        assert by_path == new_paths + old_paths
        counts.update(read=read,read_new=read_new,read_old=read_old,
                      idle_read=idle_read,essential=len(required),essential_new=len(required_new),
                      silent_read=silent_read,both=both,only_read=read-both)
        fresh = nxt.keys()-age.keys()
        infer_old = len(conclusions)-len(fresh & conclusions)
        counts['only_infer'] += infer_old-both
        counts['neither'] += len(age)-read-infer_old+both
        for prefix, bucket in [('miss',fresh),('refresh',age.keys())]:
            counts[prefix+'_obs'] += len(obs & bucket)
            counts[prefix+'_infer'] += infer_old if prefix=='refresh' else len(fresh & conclusions)
            counts[prefix+'_both'] += sum(e in bucket and e in conclusions for e in obs)
        for e in age.keys()-nxt.keys():
            end(e,tick,'closed')
        births.update(fresh)
        for e in fresh:
            lives[e] = [tick,0,0,0,0,0,0]
        age, active = nxt, fired
        outgoing = defaultdict(int)
        for a,b in age:
            outgoing[a] |= bits[b]
    for e in sorted(lives):
        end(e,tick,'open')
    singles = {e for e,n in births.items() if n==1}
    counts['single_birth'] = len(singles & only_active_once)
    counts['single_bridge'] = len(singles & bridges)
    counts['single_final_new'] = len(singles & final_new)
    counts['ticks'] = tick
    counts['distinct'] = len(totals)
    for diff in totals.values():
        counts['greater' if diff > 0 else 'fewer' if diff < 0 else 'equal'] += 1
    assert counts['exposure']==sum(counts[key] for key in ('both','only_read','only_infer','neither'))
    assert counts['read']-counts['refresh_infer']==sum(totals.values())
    witness = []
    if example:
        closed, _, fresh, needed, idle, born, a,b, stop = example
        if rule==6:
            a,b = b,a
        witness = [a,b,-born,stop,int(closed),idle,needed,fresh]
    return [rule,k or 'inf',song['id']], counts, witness


def run(args):
    return analyze(*args)


def inspect_edges(song,rule,k):
    detail = defaultdict(Counter)
    analyze(song,rule,k,detail)
    w = csv.writer(sys.stdout,lineterminator="\n")
    metrics = ['exposure','observed','inferred','read','essential']
    w.writerow(['src','dst',*metrics])
    for (a,b),c in sorted(detail.items()):
        w.writerow([a,b,*[c[m] for m in metrics]])


def check_song1():
    """One-step removal in an isolated copy. No changes to the next input."""
    age,active = {},set()
    edge = ('g','a')
    expected = {37:{('f#','a')},38:{('B','a'),('c','a')}}
    for tick,row,obs in play(SONGS[0],4):
        nxt,fired = step(age,active,obs,4,5)
        if tick==34:
            assert edge not in age and edge in obs
        if 35<=tick<=38:
            assert edge not in fired and age[edge]==39-tick
        if tick in expected:
            assert not any(a=='g' for a,b in active)
            cut = age.copy()
            del cut[edge]
            lost = fired - step(cut,active,obs,4,5)[1]
            assert lost==expected[tick] and not age.keys() & lost
        if tick==38:
            assert edge not in nxt
            return
        age,active = nxt,fired
    raise AssertionError('missing score tick')


def check_song24():
    age,active = {},set()
    edge = ('dd','ee')
    seen = []
    for tick,row,obs in play(SONGS[23],4):
        nxt,fired = step(age,active,obs,4,5)
        if edge in fired:
            seen.append(tick)
        if tick==66:
            assert edge in obs
        if tick in (69,70):
            first = 'a' if tick==69 else 'g'
            assert (first,'dd') in active and not any(a=='dd' for a,b in active)
            cut = age.copy()
            del cut[edge]
            lost = fired-step(cut,active,obs,4,5)[1]
            assert lost=={(first,'ee')} and not age.keys() & lost
        if tick==70:
            assert edge not in nxt
        age,active = nxt,fired
    assert seen==[66]


def main():
    check_song1()
    check_song24()
    if len(sys.argv)>1:
        import argparse
        parser = argparse.ArgumentParser()
        parser.add_argument('song',type=int,choices=range(1,61))
        parser.add_argument('rule',type=int,choices=[5,6])
        parser.add_argument('k',choices=['4','5','6','inf'])
        args = parser.parse_args()
        return inspect_edges(SONGS[args.song-1],args.rule,None if args.k=='inf' else int(args.k))
    jobs = [(s,r,k) for k in (4,5,6,None) for r in (5,6) for s in SONGS]
    grouped = defaultdict(Counter)
    with ProcessPoolExecutor(max_workers=4) as pool, (HERE/'observed.csv').open('w') as fout, (HERE/'examples.csv').open('w') as fx:
        w = csv.writer(fout,lineterminator='\n')
        ex = csv.writer(fx,lineterminator='\n')
        w.writerow(['rule','k','song'] + METRICS)
        ex.writerow('rule k song src dst born stop closed idle_reads essential_reads essential_new'.split())
        for key,c,witness in pool.map(run,jobs):
            w.writerow(key+[c[m] for m in METRICS])
            if witness:
                ex.writerow(key+witness)
            grouped[tuple(key[:2])].update(c)
            if key[-1]==60:
                fout.flush()
                print(key,flush=True)
    with (HERE/'observed_total.csv').open('w') as fout:
        w = csv.writer(fout,lineterminator='\n')
        w.writerow(['rule','k']+METRICS)
        for key,c in grouped.items():
            w.writerow([*key,*[c[m] for m in METRICS]])


if __name__ == '__main__':
    main()
