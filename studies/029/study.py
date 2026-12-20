from pathlib import Path
import sys,subprocess
from importlib import import_module
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]))
r=import_module('studies.028.run')
def case(i,seed=1,pre=0,only=0,clock='local',duration=128):
    names,seq=r.bach(i)
    target=names.index('c')*len(names)+names.index('A') if i==19 else -1
    return r.packet(names,seq,i,5 if i==19 else 3,seed,target,only,clock,pre,duration*4)
if __name__=='__main__':
    data=''.join(case(19,s) for s in (1,2,3))+case(19,pre=54)+case(19,pre=54,only=1)
    data+=case(1,clock='sync',duration=7000)+''.join(case(1,s,duration=7000) for s in (1,2,3))
    out=subprocess.run(['/tmp/events29','trace'],input=data,capture_output=True,text=True)
    if out.returncode:print(out.stderr[-400:]);out.check_returncode()
    common='song,clock,seed,pre,only,policy,'
    (here/'results.csv').write_text(common+'horizon,g0,f0,g,f,peak,births,expires,last128,last_birth,death,overlaps,triangles,queued,high,limit,entry,span,batches,wp,wt,shift,changed,starved,freeze_wp,freeze_wt\n'+out.stdout)
    (here/'trace.csv').write_text(common+'step,paths,requests,fired,reads,slots,g,f,queued\n'+out.stderr)
