set -eu
cd "$(dirname "$0")"
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
g++ -std=c++17 -O3 post.cpp -o "$d/post"
for a in pin cueConfirm missConfirm absentConfirm;do for s in 3 4 5;do echo "$a $s";done;done | xargs -P4 -n2 sh -c '"$0/post" "$1" "$2" > "$0/$1-$2.csv" 2> "$0/$1-$2.detail"' "$d"
echo arm,seed,clock,first,t,lag,previous,visible,allRemoved,targetRemoved,diff,tie,storedPlus,activePlus,cPlus,votePlus,voteMinus,ties,present,removed,noC,noD,mergeH,WH,WaH,FH,voteT,actT,present4T,actNoCT,actNoDT,positive4T,PH,actionID,signID,routesPresent,routesRemoved,shared > post.csv
cat "$d"/*.csv >> post.csv
python summarize.py
echo arm,seed,clock,t,window,n,changed,p4,q4,pUnique4,qUnique4,pVote4,qVote4,first,pPlus,qPlus,pMinus,qMinus,pWin,qWin,pTies,qTies > delays.csv
cat "$d"/*.detail >> delays.csv
python verify.py
