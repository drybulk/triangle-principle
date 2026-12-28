set -eu
cd "$(dirname "$0")"
g++ -O3 -std=c++17 guard.cpp -o tmp/guard
for f in raw/*.csv;do a=$(basename "$f" .csv); if test -s tmp/$a.cached && test tmp/$a.cached -nt "$f" && test tmp/$a.cached -nt guard.cpp && test -f tmp/$a.sig;then cp tmp/$a.cached tmp/$a.guard;else echo "$a";fi;done |xargs -r -P3 -n1 sh -c 'tmp/guard "$1" > tmp/$1.guard' run
echo tape,beats,rollback,changed,inert,eligibleOld,eligibleNew,creditChanges5,up5,downChanges5 > guard.csv
cat tmp/*.guard >>guard.csv
echo tape,t,G45,F45,pivots,path4,pivotMask,creditMask > routes.csv
cat tmp/*.sig >>routes.csv
