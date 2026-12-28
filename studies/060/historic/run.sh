#!/bin/bash
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cp ../../054/tier/{live,mind54,food}.py "$work/"
g++ -O3 -std=c++17 -fPIC -shared ../../054/tier/graph.cpp -o "$work/graph.so"
export PYTHONPATH="$MADANG:$work" OPENBLAS_NUM_THREADS=1
python scene.py
g++ -O3 -std=c++17 branch.cpp -o "$work/branch"
"$work/branch" > trials.csv
python verify.py
