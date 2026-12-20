from run import *
def audit(args):
    i,rule,k,protect,clock,seed=args
    names,seq=bach(i,8 if k==6 else 4)
    data=packet(names,seq,i,rule,k,protect,clock,seed,128)
    return subprocess.check_output(['/tmp/audit28'],input=data,text=True)
def write(name,head,items):
    with ThreadPoolExecutor(3) as pool,open(HERE/name,'w') as f:
        print('song,rule,k,protect,clock,seed,'+head,file=f)
        for row in pool.map(audit,items):f.write(row)
if __name__=='__main__':
    if 'controls' in sys.argv:
        write('controls.csv','initial_g,initial_f,g,f,conflicts',product(range(1,61),[3],[8],[1],['off','split','whole'],[1]))
    else:
        rows=list(csv.DictReader(open(HERE/'results.csv')))
        assert len(rows)==2358
        write('cycles.csv','period,span,wperiod,changed_states,events',[(int(d['song']),int(d['rule']),int(d['k']),int(d['protect']),d['clock'],int(d['seed'])) for d in rows if int(d['wperiod'])>2])
