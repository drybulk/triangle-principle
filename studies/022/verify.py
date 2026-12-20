"""Check the original aggregate output against independent per-case logs."""
import ast
import csv
import re
from collections import Counter
from pathlib import Path
HERE = Path(__file__).resolve().parent


def rows(name):
    with (HERE / (name+'.csv')).open() as f:
        return [{k:int(v) if v.lstrip('-').isdigit() else v for k,v in row.items()}
                for row in csv.DictReader(f)]


def check():
    scan, delay, cuts = map(rows, ['scan', 'retime', 'mutual'])
    counts = Counter()
    assert len(scan)==1800 and len(delay)==16552
    assert all(x['distinct_G']==1 for x in scan)
    for line in (HERE/'reference.txt').read_text().splitlines():
        numbers=list(map(int,re.findall(r'\d+',line)))
        if line.startswith('[SCAN]'):
            rate, rule = numbers
        elif 'periods=' in line:
            k, alive, partial, asym = numbers[:4]
            rr=[x for x in scan if (x['rate'],x['rule'],x['ttl'])==(rate,rule,k)]
            assert len({x['song'] for x in rr})==len(rr)==60
            live=[x for x in rr if x['stored']]
            assert alive==len(live)
            assert partial==sum(x['stored']<x['closure'] for x in live)
            assert asym==sum(x['asymmetric'] for x in live)
            avg=sum(x['stored']/x['closure'] for x in live)/max(1,alive)
            assert f'avg_G/TC={avg:.3f},' in line
            assert Counter(x['period'] if x['stored'] else 'dead' for x in rr)==ast.literal_eval(line.split('periods=')[1])
            counts['scan']+=1
        elif 'trials=' in line:
            r,k,*expected=numbers
            rr=[x for x in delay if (x['rule'],x['ttl'])==(r,k)]
            assert expected==[len(rr),sum(x['flip'] for x in rr),
                sum(x['different_G'] and not x['flip'] for x in rr),
                sum(x['different_F'] and not x['different_G'] for x in rr),
                len({x['song'] for x in rr if x['different_G']}),60]
            counts['delay']+=1
        elif 'states=' in line:
            k,*expected=numbers
            rr=[x for x in cuts if x['ttl']==k and x['phase']==-1]
            assert expected==[len(rr),sum(x['directions'] for x in rr),
                sum(x['pairs'] for x in rr),len({x['song'] for x in rr if x['pairs']}),
                sum(x['pairs'] for x in cuts if x['ttl']==k and x['phase']==0)]
            counts['mutual']+=1
    assert counts==dict(scan=30,delay=4,mutual=3)
    print(counts)


if __name__=='__main__':
    check()
