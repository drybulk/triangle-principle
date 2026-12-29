from pathlib import Path
import sys
sys.path.insert(0,str(Path('../..').resolve()))
from score import SONGS
for s in SONGS:
    notes=sorted(set().union(*s['seq'])-{'rest'})
    frames=[sum(1<<(notes.index(x)+1) for x in set(row)-{'rest'}) for row in s['seq']]
    print(s['id'],len(notes)+1,len(frames),*frames)
