"""Score the 15 Tier 1 traces from live.py without opening or modifying World."""
import argparse
import csv
from itertools import islice
from pathlib import Path
from statistics import mean

HERE = Path(__file__).resolve().parent
DAY = 12_000
ARMS = ('random', 'pin', 'cueConfirm', 'missConfirm', 'absentConfirm')
SEEDS = (3, 4, 5)


def longest(track):
    """Max elapsed awake ticks inside 2 m from a start; None breaks the run."""
    best = 0
    begin = 0
    for end in range(len(track)+1):
        if end < len(track) and track[end] is not None:
            continue
        for start in range(begin, end):
            probe = start + best + 1
            if probe >= end:
                break
            x, y = track[start]

            def near(j):
                u, v = track[j]
                return (u-x)**2 + (v-y)**2 <= 4

            # To beat best, the run has to include probe AND every earlier point.
            if not near(probe) or not all(near(i) for i in range(start+1, probe, 32)):
                continue
            if not all(near(i) for i in range(start+1, probe)):
                continue
            while probe+1 < end and near(probe+1):
                probe += 1
            best = probe-start
        begin = end+1
    return best


def ratio(a, b):
    return a/b if b else None


def evaluate(rows):
    """Use one decision before and one resulting state after each transition."""
    track, squares = [], [set() for _ in rows[::DAY]]
    use = bend = both = episodes = 0
    was_possible = False
    inside = weak = low = meals = faints = 0
    gained = lying = energy = 0.
    prev = float(rows[0]['energy'])
    asleep = rows[0]['sleep']
    for t, row in enumerate(rows):
        if int(row['t']) != t or row['sleep'] != asleep or row['events'] is None:
            raise ValueError(f'incomplete or discontinuous transition {t}')
        if (float(row['move']) != .5 or float(row['turn']) not in (-.5, 0., .5)
                or int(row['useKey']) or int(row['bendKey'])):
            raise ValueError('new motor repertoire: re-evaluate executable opportunities')
        events = row['events'].split()
        meals += events.count('eat')
        faints += events.count('faint')
        if meals:
            raise ValueError('need food object IDs to classify actual meals')
        held = bool(int(row['held']))
        a = not asleep and (held or row['use'] in ('eat', 'pick'))
        b = not asleep and (held or row['bend'] in ('eat', 'pick'))
        use += a
        bend += b
        both += a and b
        episodes += (a or b) and not was_possible
        was_possible = a or b

        now = float(row['afterE'])
        rise = max(0., now-prev)
        gained += rise
        if asleep == 'faint':
            lying += rise
        prev, asleep = now, row['afterSleep']
        energy += now
        low += now <= .30
        weak += asleep == 'faint'
        x, y = (round(float(row[k])*100)/100 for k in ('X', 'Y'))
        inside += -7 <= x <= 24 and -11 <= y <= 11
        squares[t//DAY].add((int(x//1), int(y//1)))
        track.append(None if asleep else (x, y))

    n = len(rows)
    opportunities = use+bend-both
    return dict(lived_ticks=n, weak_ticks=weak, meals_eaten=meals, bread=0, fruit=0,
                mushroom=0, energy_from_eating=0, faints=faints,
                lying_recovery_frac=ratio(lying, gained), energy_from_lying=lying,
                energy_gained=gained, mean_energy=energy/n, low_energy_frac=low/n,
                squares_a_day=mean(map(len, squares)), longest_stay_awake_days=longest(track)/DAY,
                beyond_fence_frac=(n-inside)/n, in_fence_frac=inside/n,
                usable_opportunities=opportunities, eat_per_opportunity=ratio(meals, opportunities),
                use_ticks=use, bend_use_ticks=bend, both_ticks=both, exposure_runs=episodes,
                executable_opportunities=0, eat_per_executable=None)


def read_timing():
    with (HERE/'timing.csv').open() as f:
        raw = list(csv.DictReader(f))
    data = {}
    for r in raw:
        key = (r['arm'], int(r['seed']), int(r['ticks']))
        if key in data:
            raise ValueError(f'duplicate timing record {key}')
        data[key] = r
    return data


def metadata(arm, seed, n, timing):
    graph = arm != 'random'
    t = timing.get((arm, seed, n))
    if t is None:
        other = [v for (a, s, _), v in timing.items() if a == arm and s == seed]
        if len(other) == 1:
            t = other[0]
    if graph and t is None:
        raise ValueError(f'missing timing for {arm} {seed} {n}')
    t = t or {}
    return dict(arm=arm, seed=seed, ticks=n, wrapper_version='cd40bca', edition=2,
                season='spring', energy_rate=1, senses='body+hearing' if graph else 'unused',
                macros=3, ticks_per_decision=1, adapter_proxy=0,
                state_bytes_start=2882 if graph else None, state_bytes_end=2882 if graph else None,
                delta_bytes=0 if graph else None, timing_ticks=t.get('ticks'),
                **{k: t.get(k) for k in ('ms_median','ms_p99','check','off_match','on_match')})


def pooled(detail):
    """Pool exposures and gains, not seed ratios. Other means have equal durations."""
    out = []
    for n in (DAY, 3*DAY):
        for arm in ARMS:
            group = [r for r in detail if r['ticks'] == n and r['arm'] == arm]
            row = dict(arm=arm, ticks_per_seed=n, seeds=len(group), wrapper_version='cd40bca',
                       exposed_seeds=sum(r['usable_opportunities'] > 0 for r in group))
            for key in ('lived_ticks','weak_ticks','meals_eaten','bread','fruit','mushroom',
                        'energy_from_eating','faints','energy_from_lying','energy_gained',
                        'usable_opportunities','use_ticks','bend_use_ticks','both_ticks',
                        'exposure_runs','executable_opportunities'):
                row[key] = sum(r[key] for r in group)
            for key in ('mean_energy','low_energy_frac','squares_a_day','longest_stay_awake_days',
                        'beyond_fence_frac','in_fence_frac'):
                row[key] = mean(r[key] for r in group)
            row['eat_per_opportunity'] = ratio(row['meals_eaten'], row['usable_opportunities'])
            row['lying_recovery_frac'] = ratio(row['energy_from_lying'], row['energy_gained'])
            out.append(row)
    return out


def write(name, rows):
    with (HERE/name).open('w', newline='') as f:
        w = csv.DictWriter(f, rows[0], lineterminator='\n')
        w.writeheader()
        for row in rows:
            w.writerow({k: round(v, 9) if isinstance(v, float) else v for k, v in row.items()})


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--smoke', type=int, metavar='TICKS', help='read a prefix only, write nothing')
    limit = parser.parse_args().smoke
    if limit is not None and not 0 < limit <= 3*DAY:
        parser.error('choose 1..36000')
    timing = {} if limit else read_timing()
    detail = []
    for arm in ARMS:
        for seed in SEEDS:
            with (HERE/'raw'/f'{arm}-{seed}.csv').open() as f:
                reader = csv.DictReader(f)
                rows = list(islice(reader, limit)) if limit else list(reader)
            if len(rows) != (limit or 3*DAY):
                raise ValueError(f'incomplete trace {arm} {seed}: {len(rows)}')
            if limit:
                print(arm, seed, limit, evaluate(rows)['usable_opportunities'])
                continue
            for n in (DAY, 3*DAY):
                detail.append({**metadata(arm, seed, n, timing), **evaluate(rows[:n])})
    if not limit:
        summary = pooled(detail)
        write('score.csv', detail)
        write('summary.csv', summary)


if __name__ == '__main__':
    main()
