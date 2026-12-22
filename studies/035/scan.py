from pairs import *
import subprocess
data=[]
for s in SONGS:
    seq=list(play(s));data.append(len(seq))
    for t,_,o in seq:
        data.append(len(o))
        for a,b in sorted(o):data.extend((names.index(a),names.index(b)))
    rows=scenes(s);data.append(len(rows))
    for row in rows:data.extend(row[1:])
subprocess.run('g++ -std=c++17 -O3 -march=native score35.cpp -o /tmp/score35'.split(),check=True)
subprocess.run(['/tmp/score35'],input=' '.join(map(str,data)),text=True,check=True)
subprocess.run('g++ -std=c++17 -O3 -march=native controls.cpp -o /tmp/ctrl35'.split(),check=True)
subprocess.run(['/tmp/ctrl35'],input=' '.join(map(str,data)),text=True,check=True)
