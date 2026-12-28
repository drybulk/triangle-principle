set -eu
cd "$(dirname "$0")"
export OPENBLAS_NUM_THREADS=1
mkdir -p tmp
for k in 0 1 2 3;do
 mkdir -p tmp/$k
 cp mind57.py tmp/$k/
 g++ -std=c++17 -O3 -shared -fPIC -DCLOCK57=$k graph.cpp -o tmp/$k/graph.so
done
for k in 1 0 2 3;do for a in pin cueConfirm missConfirm absentConfirm;do for s in ON OFF;do echo "$k $a$s";done;done;done | xargs -P8 -n2 sh -c 'cd tmp/$1 && PYTHONPATH="$MADANG:$PWD" python -m madang.check "mind57:$2" --json "$2.json" > "$2.log"' run
python gates.py
for k in 0 1 2 3; do PYTHONPATH="$MADANG:$PWD/tmp/$k" python -P -c 'exec(open("size.py").read())';done
