from pathlib import Path
import pandas as pd
def read(f):return pd.read_csv(f+'.csv')
a=read('counts')
assert a.n.sum()==1105920 and a.exclusive.sum()==13697
assert (a.bothRescue==a.exclusive).all() and (a.eligible<=a.two).all()
assert not a.voteAND.sum() and not a.votepolicy.sum()
assert not a.query("phase>0").hub10diff.sum()
assert not a.query("phase>0 and link==1 and obs!='P'").source10diff.sum()
assert not a.query("obs=='Z'").hub10diff.sum()
assert not a.query("law=='absentConfirm'").early.sum()
assert (a.internal==a.n*(2+(a.phase!=1)+a.wait)).all()
assert (a.risk>=a.missRisk).all()
assert read('guard').rollback.sum()==57344
assert read('windows').query("drift!=3 and view=='source10'").four.sum()==17
assert read('paired').query("obs=='N' and wait==1 and link==0 and phase==1 and law=='absentConfirm'").finalExact.sum()==67
assert read('parity').stable.sum()==0
assert len(read('gate'))==8
assert Path('tmp/music.csv').read_bytes()==Path('../064/music.csv').read_bytes()
print('verified')
