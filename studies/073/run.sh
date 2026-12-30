set -eu
cd "$(dirname "$0")"
mkdir -p tmp
for src in guard test experience; do
 g++ -std=c++17 -O3 "$src.cpp" -o "tmp/$src"
done
tmp/guard >guard.csv
tmp/test >runs.csv
tmp/experience >experience.csv
python3 sum.py
