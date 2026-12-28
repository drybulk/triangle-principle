"""First exposure in absentConfirm seed 4. Same move, one extra key combination."""
import csv
from madang.world import World

w=World(seed=4)
b=w.add_being('guest',senses=('body','hearing'))
with open('raw/absentConfirm-4.csv') as src, open('fork.csv','w') as dest:
    o=csv.writer(dest,lineterminator='\n')
    o.writerow('t,mode,opportunity,energy_before,energy_after,events'.split(','))
    for row in csv.DictReader(src):
        t=int(row['t'])
        a={'move':[float(row['move']),float(row['turn'])]}
        if t%5000==0:print(t,flush=True)
        if t<30984:
            w.step({'guest':a})
            assert b.energy==float(row['afterE'])
            continue
        assert w.bend_and_use_would(b)[0]=='eat' and not b.sleep
        for name,extra in [('left',{'move':[.5,.5]}),('straight',{'move':[.5,0.]}),('use',{'use':1}),('bendUse',{'use':1,'bend':1}),('actual',{})]:
            h=w.fork()
            e=h.step({'guest':a|extra})
            o.writerow([t,name,'bendUse',b.energy,h.beings['guest'].energy,' '.join(x['event'] for x in e)])
            h.close()
        break
w.close()
