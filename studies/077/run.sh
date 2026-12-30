set -eu
cd "$(dirname "$0")"
mkdir -p tmp
pids=()
for s in guard test reverse audit probe; do
 (g++ -O3 -std=c++17 "$s.cpp" -o "tmp/$s" &&
 "tmp/$s" >"$s.csv") & pids+=($!)
done
for p in "${pids[@]}";do wait "$p";done
python3 verify.py
