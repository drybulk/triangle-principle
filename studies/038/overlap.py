"""Reproduce study 37, side=one, as weighted pairs and split the support."""
from pathlib import Path
import numpy as np
import pandas as pd

ROOT = Path(__file__).resolve().parent
PREV = ROOT.parent / '037'
BASE = ['id', 'row', 'b', 'c', 'a']
PAIR = BASE + ['t1', 't2']
MEASURES = ['hit', 'im', 'late']


def pairs(v, extra):
    keys = BASE + extra
    k = keys + ['t'] + MEASURES
    x = v.loc[v.r == 1, k].merge(v.loc[v.r == 2, k], on=keys, suffixes=('1', '2'))
    assert not x.duplicated(PAIR).any()
    n = x.groupby(keys).ngroups
    x['weight'] = 1 / (n * x.groupby(keys).t1.transform('size'))
    for s in MEASURES:
        x[s] = x[s+'1'] - x[s+'2']
    return x, n


def report(w, mode, x, y, n, ref):
    common_targets = pd.MultiIndex.from_frame(x[BASE]).isin(pd.MultiIndex.from_frame(y[BASE]))
    common_pairs = pd.MultiIndex.from_frame(x[PAIR]).isin(pd.MultiIndex.from_frame(y[PAIR]))
    assert not (common_pairs & ~common_targets).any()
    whole = ref.loc[(w, mode, 'one')]
    assert n == whole.n
    if n:
        assert np.isclose(x.weight.sum(), 1)
        for s in MEASURES:
            for arm in ('1', '2'):
                assert np.isclose(x.weight @ x[s+arm], whole[s+arm])
        assert np.isclose(x.weight @ x.hit, whole['diff'])
        assert np.isclose(x.weight @ x.late, whole.diffLate)
    parts = {'all': x, 'sharedTarget': x[common_targets], 'exclusiveTarget': x[~common_targets],
             'sharedPair': x[common_pairs], 'exclusivePair': x[~common_pairs],
             'sharedTargetOtherPair': x[common_targets & ~common_pairs]}
    for name, z in parts.items():
        data = dict(world=w, mode=mode, strataTotal=n, part=name,
                    targets=len(z[BASE].drop_duplicates()), pairs=len(z),
                    mass=z.weight.sum() if n else None)
        for s in MEASURES:
            data[s+'Contribution'] = z.weight @ z[s] if n else None
            data[s+'Diff'] = np.average(z[s], weights=z.weight) if len(z) else None
            data[s+'Uniform'] = z[s].mean()
        yield data


def main():
    ref = pd.read_csv(PREV/'matched.csv').set_index(['world','mode','side'])
    out = []
    for w in ref.index.unique(level=0):
        d = pd.read_pickle(PREV/(w+'.pkl'))
        d = d[(d.both == 0) & (d.r != 3)]
        x, nx = pairs(d, ['age'])
        y, ny = pairs(d, ['bin', 'steps'])
        out.extend(report(w, 'exact', x, y, nx, ref))
        out.extend(report(w, 'joint', y, x, ny, ref))
    df = pd.DataFrame(out)
    for _, v in df.groupby(['world','mode']):
        for m in ['mass', 'hitContribution', 'imContribution', 'lateContribution']:
            z = v.set_index('part')[m]
            if pd.notna(z['all']):
                assert np.isclose(z['all'], z.sharedPair + z.exclusivePair)
                assert np.isclose(z['all'], z.sharedTarget + z.exclusiveTarget)
                assert np.isclose(z.sharedTarget, z.sharedPair + z.sharedTargetOtherPair)
    df.to_csv(ROOT/'overlap.csv', index=False, float_format='%.10g')


if __name__ == '__main__':
    main()
