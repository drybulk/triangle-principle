set -eu
cd "$(dirname "$0")"
mkdir -p tmp
g++ -O3 -std=c++17 replay.cpp -o tmp/run
for a in cueConfirm missConfirm absentConfirm pin;do for s in 3 5 4;do echo "$a $s";done;done|xargs -P6 -n2 tmp/run
echo arm,seed,clock,up,down,idle,actionC,droppedC,CedgeTicks,Creads,Cticks,CnonTie,Cchanged,rawVotes,nonTie,unique,positive,allPositive,focusLateNonTie,opportunities,use,maxG,paused,ageing,pausedBeats,births,deaths,born,died,Gsum,maxAge > replay.csv
cat tmp/*-[345] >> replay.csv
echo arm,seed,clock,t,phase,action,upMask,downMask > events.csv
cat tmp/*.events >> events.csv
echo arm,seed,clock,t,action,sign,first,firstF,second,secondF,path,num,prev,lastPlus,life,born45,died45,births45,deaths45 > support.csv
cat tmp/*.support >> support.csv
g++ -std=c++17 -O3 origin.cpp -o tmp/origin
tmp/origin > origin.csv
python verify.py
g++ -O3 -std=c++17 snapshot.cpp -o tmp/snapshot
tmp/snapshot > snapshot.csv
