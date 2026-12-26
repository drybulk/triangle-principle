set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for p in chorale delay tail; do
    g++ -O3 -std=c++17 "$p.cpp" -o "$tmp/$p"
done
python ../043/feed.py > "$tmp/input"
"$tmp/chorale" < "$tmp/input"
"$tmp/delay" > delay.csv
"$tmp/tail" > tail.csv
python check.py
