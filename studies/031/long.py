from fork15 import *
from importlib import import_module
import subprocess
r=import_module('studies.028.run')
names,seq=r.bach(1)
data=r.packet(names,seq,1).split(' ',1)[1]
with open(here/'long.csv','w') as f:
    subprocess.run(['/tmp/long31'],input=data,text=True,stdout=f,check=True)
