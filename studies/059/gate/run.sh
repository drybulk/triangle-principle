set -eu
cd "$(dirname "$0")"
export OPENBLAS_NUM_THREADS=1
mkdir -p tmp
configs="0 10 11 15 20 30 31 35 37 38 40 41 45 47 48 50 51 55 57 58 60"
for k in $configs;do
 mkdir -p tmp/$k
 cp ../../058/gate/mind58.py tmp/$k/mind59.py
 g++ -std=c++17 -O3 -shared -fPIC -DCLOCK59=$k graph.cpp -o tmp/$k/graph.so
done
for k in $configs;do for a in pin cueConfirm missConfirm absentConfirm;do for s in ON OFF;do echo "$k $a$s";done;done;done | xargs -P8 -n2 sh -c 'cd tmp/$1 && PYTHONPATH="$MADANG:$PWD" python -m madang.check "mind59:$2" --json "$2.json" > "$2.log"' run
python gates.py
for k in $configs; do PYTHONPATH="$MADANG:$PWD/tmp/$k" python -P -c 'exec(open("size.py").read())';done
