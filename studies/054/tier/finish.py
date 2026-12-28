"""Run per-trajectory replays once physical paths are complete."""
import concurrent.futures as cf
import subprocess as sp
from pathlib import Path
import time,sys

names=[f'{arm}-{seed}' for arm in ['random','pin','cueConfirm','absentConfirm','missConfirm'] for seed in (3,4,5)]
sp.run(['g++','-O3','-std=c++17','audit.cpp','-o','/tmp/audit54final'],check=True)
def process(name):
    sp.run(['/tmp/audit54final','36000',name],check=True)
    print('checked',name,flush=True)
def complete(name):
    p=Path('raw/'+name+'.csv')
    if not p.exists() or p.stat().st_size<1000:return False
    with p.open('rb') as f:
        f.seek(-1000,2)
        return f.read().splitlines()[-1].startswith(b'35999,')
with cf.ThreadPoolExecutor(max_workers=3) as pool:
    futures=[]
    pending=set(names)
    while pending:
        for name in sorted(pending):
            if complete(name):
                futures.append(pool.submit(process,name))
                pending.remove(name)
        if pending:
            if '--wait' not in sys.argv:raise RuntimeError(sorted(pending))
            time.sleep(20)
    for f in futures:f.result()
for dest in ('off.csv','audit.csv'):
    with open(dest,'wb') as out:
        for i,name in enumerate(names):
            with open('raw/'+name+'.'+dest,'rb') as f:
                if i:f.readline()
                out.write(f.read())
sp.run([sys.executable,'score.py'],check=True)
