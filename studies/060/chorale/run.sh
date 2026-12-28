set -eu
cd "$(dirname "$0")"
mkdir -p tmp
g++ -std=c++17 -O3 witness.cpp -o tmp/witness
tmp/witness > witness.csv
g++ -std=c++17 -O3 compare.cpp -o tmp/compare
python3 ../../043/feed.py | tmp/compare > tmp/rows.csv
python3 verify.py
