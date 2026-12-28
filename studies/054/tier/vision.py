# Additional control after startup. No observations from this probe reach any scored life.
from probe54 import check
from score import write
from pathlib import Path
write('vision.csv',[row for p in sorted(Path('raw').glob('*-0.pkl')) for row in check(p,1,True)])
