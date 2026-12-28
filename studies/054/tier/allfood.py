"""Food removal and signal-free tie action at every actual food opportunity."""
from probe54 import *
from score import write,rows
from concurrent.futures import ProcessPoolExecutor

def replay(path):
    a,seed=path.stem.split('-')
    data=list(rows(path))
    moments=[i for i,r in enumerate(data) if r['bend'] in ('eat','pick') and not r['sleep']]
    first=moments[0]
    with open(f'raw/{path.stem}-{first}.pkl','rb') as f:snap,state,rng,ready=pickle.load(f)
    assert ready
    w=World.from_snapshot(snap);b=w.beings['guest']
    m=Track1Mind(mind54.Engine('pin' if a=='random' else a));m.restore(state)
    out=[]
    try:
        for t in range(first,moments[-1]+1):
            r=data[t];obs=sense(w,b)
            def decide(h,guest):
                temp=Track1Mind(mind54.Engine('pin' if a=='random' else a));temp.restore(m.state())
                ob=sense(h,guest)
                sig=temp.number(ob)
                mask,tie,s=temp.engine.decision(ob,sig)
                values.append((mask,s[1:3]))
                return mind54.MOVES[(mind54.advance(rng)>>30) if a=='random' else s[0]-1].copy()
            if t in moments:
                values=[]
                info=probe(w,b,decide)
                assert info['eat_present']==int(bool(r['food'])) and info['usable_present']
                tie=int(r['tie'])+1
                assert info['action_present']==__import__('json').dumps(mind54.MOVES[int(r['action'])-1],separators=(',',':'),sort_keys=True)
                other=w.fork()
                try:eaten=sum(e['event']=='eat' for e in other.step({'guest':mind54.MOVES[tie-1].copy()}))
                finally:other.close()
                out.append(dict(arm=a,seed=seed,chosen=r['action'],tie1=tie,ties=r['ties'],eat_if_tie=eaten,
                    positive=r['pos'],negative=r['neg'],mask_diff=int(values[0][0]!=values[1][0]),
                    vote_diff=int(values[0][1]!=values[1][1]) if a!='random' else 0,**info))
            act=m.act(obs)
            if a=='random':
                rng=mind54.advance(rng);act=mind54.MOVES[rng>>30].copy()
            assert act==mind54.MOVES[int(r['action'])-1]
            w.step({'guest':act})
            assert b.energy==float(r['afterE'])
    finally:w.close()
    return out

if __name__=='__main__':
    with ProcessPoolExecutor(4) as pool:
        write('opportunities.csv',[r for block in pool.map(replay,sorted(Path('raw').glob('*-?.csv'))) for r in block])
