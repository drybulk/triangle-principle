set -eu
cd "$(dirname "$0")"
mkdir -p tmp
g++ -O3 -std=c++17 replay.cpp -o tmp/run
for a in cueConfirm missConfirm absentConfirm pin;do for s in 3 5 4;do echo "$a $s";done;done|xargs -P6 -n2 tmp/run
echo arm,seed,encoding,multi,up,down,idle,actionC,droppedC,CedgeTicks,Creads,Cticks,CnonTie,Cchanged,rawVotes,nonTie,unique,positive,allPositive,focusLateNonTie,opportunities,use,maxG > replay.csv
cat tmp/*-[345] >> replay.csv
echo arm,seed,encoding,multi,t,phase,action,upMask,downMask > events.csv
cat tmp/*.events >> events.csv
echo arm,seed,encoding,multi,t,action,sign,first,firstF,second,secondF,path,num > support.csv
cat tmp/*.support >> support.csv
python summarize.py
g++ -O3 -std=c++17 single.cpp -o tmp/single
tmp/single
