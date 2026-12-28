set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD" OPENBLAS_NUM_THREADS=1
g++ -std=c++17 -O3 -shared -fPIC graph.cpp -o graph.so
for s in 3 4 5;do for a in random pin cueConfirm missConfirm absentConfirm; do echo "$a $s";done;done | xargs -n2 -P15 python live.py
