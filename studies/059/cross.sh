set -eu
cd "$(dirname "$0")"
mkdir -p tmp
g++ -O3 -std=c++17 cross.cpp -o tmp/cross
for a in pin cueConfirm missConfirm absentConfirm;do for s in 3 4 5;do echo "$a-$s";done;done|xargs -P4 -n1 tmp/cross
echo tape,mode,arm,t,winner,ties,cancel,sub1,sub2,sub3,actual,Cticks,available,changed > cross.csv
cat tmp/*.cross >>cross.csv
