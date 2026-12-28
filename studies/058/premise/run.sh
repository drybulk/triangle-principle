set -eu
cd "$(dirname "$0")"
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
g++ -O3 -std=c++17 trace.cpp -o "$d/trace"
for arm in cueConfirm missConfirm;do for c in 1 2;do echo "$arm $c $d"; done;done | xargs -P4 -n3 "$d/trace"
p='arm,t,clock,H,worldTick,action,sign,pivot'
echo "$p,nPresent,nRemoved,remainingBeats,premises,Fedges,Gedges,readEdges,differentW,differentCount,equalCount,changedTriples,oneCutSame,allCutDiff,allCutF,ttlU,ttlV,ttlP,ttlR,diffBytes,oneTTLMatches,firstFH,firstFT,firstStateP,firstStateR,ttlDiff,incidentTTL,singleFvsP,singleFvsR" > summary.csv
cat "$d"/*.summary >> summary.csv
echo "$p,source,dest,extra,preP,preR,afterP,afterR,firstFH,nF,firstGH,nG,firstReadH,nRead" > edges.csv
cat "$d"/*.edge >> edges.csv
