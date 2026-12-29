"""Instrument frozen live.py to checkpoint three ticks before every recorded opportunity."""
from pathlib import Path
import csv,sys
seed=int(sys.argv[1])
rows=[r for r in csv.DictReader(open('../060/causal_probe.csv')) if int(r['seed'])==seed and r['remove']=='0']
targets={(int(r['t'])-3,r['arm']) for r in rows}
stop=max(t for t,a in targets)+4
keep={3:'M7absentConfirmON',4:'M6absentConfirmON'}.get(seed)
src=Path('../060/live.py').read_text().replace('if not sl and',"""matched=[a for a in keys if (t,a) in targets]
        if matched:
            with open(f'raw/pre-{seed}-{t+3}-{idx}.pkl','wb') as fp:
                pickle.dump((w.snapshot(),{a:minds[a].state() for a in matched}),fp)
        if not sl and""").replace('groups=nxt',"""groups=nxt
      if t+1==stop:
        for sim,keys in groups:
            if keep not in keys:sim.close()
        groups=[(sim,[keep]) for sim,keys in groups if keep in keys]
        if not groups:break""")
exec(compile(src,'../060/live.py','exec'))
