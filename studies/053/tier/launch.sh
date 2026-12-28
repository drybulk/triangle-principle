set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD/../../052/gate" OPENBLAS_NUM_THREADS=1
g++ -O3 -std=c++17 -fPIC -shared ../../052/gate/graph.cpp -o ../../052/gate/graph.so
for s in 3 4 5;do for a in pin cueConfirm missConfirm absentConfirm random; do echo "$a $s";done;done | xargs -n2 -P15 python live.py
