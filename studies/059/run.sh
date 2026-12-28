set -eu
cd "$(dirname "$0")"
mkdir -p tmp
g++ -O3 -std=c++17 audit.cpp -o tmp/run
for m in 6 5 0 1 2 3 4;do for a in pin cueConfirm missConfirm absentConfirm;do for s in 3 4 5;do echo "$a $s $m";done;done;done | xargs -P7 -n3 tmp/run
echo arm,seed,mode,clock,t,kind,prev,pivots,I10,both10,W10,I01,both01,W01,i10mask,b10mask,w10mask,i01mask,b01mask,w01mask,G45,F45,F04,path4,I04,W04,W45mask,C45 > paths.csv
cat tmp/*.diag >> paths.csv
echo arm,seed,mode,clock,up,down,correct,wrong,filtered,Gsum,C45ticks,C45available > runs.csv
cat tmp/*.run >>runs.csv
echo arm,seed,mode,clock,t,prev,promoted,ate > events.csv
cat tmp/*.ev >>events.csv
echo arm,seed,mode,clock,t,replaceAction,upMask > probe.csv
cat tmp/*.test >> probe.csv
echo arm,seed,clock,t,kind,previousG45,previousF45,W45mask,G45,F45,F04,I04,fresh45,refire45 > causes.csv
cat tmp/*.origin >> causes.csv
