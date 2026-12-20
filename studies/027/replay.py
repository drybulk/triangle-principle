from run import here, SONGS, play, subprocess, tempfile
import csv
from concurrent.futures import ThreadPoolExecutor

def data(case):
    rate,r,k,s=[int(case[key]) for key in ('rate','rule','k','song')]
    song=SONGS[s-1]
    assert song['id']==s
    v=sorted({a for row in song['seq'] for a in row}-{'rest'})
    frames=list(play(song,rate))
    yield ' '.join(map(str,[rate,s,len(v),len(frames),r,k,int(case['mode']=='both'),1 if case['feedback']=='ignite' else 2,case['onset'],case['period'],case['wperiod']]))
    for _,_,obs in frames:
        rows=[0]*len(v)
        for a,b in obs:rows[v.index(a)]|=1<<v.index(b)
        yield ' '.join(map(str,rows))

if __name__=='__main__':
    with (here/'results.csv').open() as f:
        cases=[x for x in csv.DictReader(f) if x['gate']=='all' and x['feedback']!='protect' and int(x['wperiod'])>2]
    assert len(cases)==51
    with tempfile.TemporaryDirectory() as tmp:
        from pathlib import Path
        exe=Path(tmp)/'replay'
        subprocess.run(['g++','-std=c++17','-O3',here/'replay.cpp','-o',exe],check=True)
        def part(i):
            path=Path(tmp)/str(i)
            subprocess.run([exe,path],input='\n'.join(data(cases[i])),text=True,check=True)
            return path.read_text()
        with ThreadPoolExecutor(5) as pool,(here/'events.csv').open('w') as f:
            f.write('rate,rule,k,mode,feedback,song,wp,distinct_G,stage,multi,events,paths,eligible,two_paths,tests,broken,same_G,paired_same_G,any_break,any_same_G,shifted,unresolved,both_break,both_same,matched_tests,matched_break,matched_same\n')
            for block in pool.map(part,range(len(cases))):
                f.write(block);f.flush()
