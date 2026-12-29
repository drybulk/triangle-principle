"""Use physical scene and donor as units. No independent-trial inference."""
from scenes import *
from report import save,agg
cols='n cmd maskedCmd toward4 away4 netUp4Q netDown4Q openP pivotP useP maskedUseP openR pivotR useR maskedUseR'
out=[]
for mode in (6,7):
    rs=[{k:int(v) for k,v in r.items()} for r in read('multi.csv') if int(r['mode'])==mode]
    dirty={scene(r) for r in read('approach.csv') if r['other']=='True'}
    for name,b in [('all',rs),('objectsOnly',[r for r in rs if scene(r) not in dirty])]+[(f"seed{i}",[r for r in rs if r['seed']==i and scene(r) not in dirty]) for i in (3,4,5)]:
        a=agg(b,cols)
        c=lambda r:r['netUp4Q']-r['netDown4Q']
        d=lambda r:r['useP']-r['useR']
        h=lambda r:r['maskedUseP']-r['maskedUseR']
        assert d(a)==a['toward4']-a['away4']
        out.append(dict(mode=mode,subset=name,scenes=len(b),**a,delta=d(a),without=h(a),interaction=d(a)-h(a),
                         uniformInteractionQ=c(a),up=sum(c(r)>0 for r in b),down=sum(c(r)<0 for r in b),same=sum(c(r)==0 for r in b),
                         bothWays=sum(bool(r['netUp4Q'] and r['netDown4Q']) for r in b)))
save('contrast.csv',out)
effects=[]
for mode in (6,7):
    q=[r for r in out if r['mode']==mode]
    def effects_of(r):
        return dict(delta=100*r['delta']/r['n'],interaction=100*r['interaction']/r['n'],
                    uniform=25*r['uniformInteractionQ']/r['n'])
    for r in q:effects.append(dict(mode=mode,subset=r['subset'],**effects_of(r)))
    effects.append(dict(mode=mode,subset="equalSeed",**{k:sum(effects_of(r)[k] for r in q[2:])/3 for k in effects_of(q[0])}))
save('effects_pp.csv',effects)
