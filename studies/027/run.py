"""Run from any directory. Requires Python 3.10+ and a C++17 compiler."""
from pathlib import Path
import tempfile, sys, subprocess
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]))
from score import SONGS,play

def inputs(worker):
    for rate in (4,8):
        for song in SONGS:
            if song["id"] % 3 != worker: continue
            names=sorted({x for row in song['seq'] for x in row}-{'rest'})
            frames=list(play(song,rate))
            yield f"{rate} {song['id']} {len(names)} {len(frames)}"
            for _,_,obs in frames:
                row=[0]*len(names)
                for x,y in obs:
                    row[names.index(x)] |= 1<<names.index(y)
                yield " ".join(map(str,row))

if __name__=='__main__':
    with tempfile.TemporaryDirectory() as tmp:
        exe=Path(tmp)/'pilot'
        subprocess.run(['g++','-std=c++17','-O3','-Wall','-Wextra',here/'pilot.cpp','-o',exe],check=True)
        from concurrent.futures import ThreadPoolExecutor
        import csv
        def part(i):
            path=Path(tmp)/str(i)
            subprocess.run([exe,path],cwd=here,input='\n'.join(inputs(i)),text=True,check=True)
            with path.open() as f: return list(csv.reader(f))
        with ThreadPoolExecutor(3) as pool:
            tables=list(pool.map(part,range(3)))
        rows=[row for table in tables for row in table[1:]]
        assert len(rows)==38880 and all(len(row)==36 for row in rows)
        rows.sort(key=lambda x:(int(x[0]),int(x[5])))
        with (here/'results.csv').open('w',newline='') as f:
            w=csv.writer(f,lineterminator='\n')
            w.writerow(tables[0][0])
            w.writerows(rows)
