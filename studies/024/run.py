"""Run from any directory. Requires Python 3.10+ and a C++17 compiler."""
from pathlib import Path
import tempfile, sys, subprocess
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]))
from score import SONGS,play

def inputs():
    for rate in (4,8):
        for song in SONGS:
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
        subprocess.run([exe],cwd=here,input='\n'.join(inputs()),text=True,check=True)
