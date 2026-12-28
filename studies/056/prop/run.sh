set -eu
cd "$(dirname "$0")"
g++ -O3 -std=c++17 paired.cpp -o /tmp/prop56
for a in pin cueConfirm missConfirm absentConfirm;do for s in 3 4 5;do echo "$a $s";done;done|xargs -P4 -n2 /tmp/prop56
echo "arm,seed,t,multi,prior,input,mergeH,WH,WaH,PH,GH,FH,readT,actT,ties_present,ties_removed,winner_present,winner_removed,context_paths,context_votes,context_act,context_ties_present,context_ties_removed" > all.csv
for a in pin cueConfirm missConfirm absentConfirm; do for s in 3 4 5;do cat "/tmp/prop56-$a-$s.csv" >> all.csv;done;done
python prior.py
python summarize.py
g++ -O3 -std=c++17 detail.cpp -o /tmp/prop-detail56
/tmp/prop-detail56 > detail.csv
for a in pin cueConfirm missConfirm absentConfirm;do for s in 3 4 5;do echo "$a $s mute";done;done|xargs -P4 -n3 /tmp/prop56
head -1 all.csv >muted.csv
for a in pin cueConfirm missConfirm absentConfirm;do for s in 3 4 5;do cat "/tmp/muted56-$a-$s.csv" >>muted.csv;done;done
