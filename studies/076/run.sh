set -eu
cd "$(dirname "$0")"
mkdir -p tmp
for s in guard test reverse audit probe; do
 g++ -O3 -std=c++17 "$s.cpp" -o "tmp/$s"
 "tmp/$s" >"$s.csv"
done
python3 verify.py
