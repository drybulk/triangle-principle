set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for name in path raw audit tail field_replay lag chorale; do
    g++ -O3 -std=c++17 "$name.cpp" -o "$tmp/$name"
done
"$tmp/path"
"$tmp/raw"
"$tmp/audit"
"$tmp/tail" > tail.csv
"$tmp/field_replay"
"$tmp/lag"
(head -1 lag.csv; grep '^base,' lag.csv) | cut -d, -f2-7 | cmp - ../047/timing.csv
python ../043/feed.py > "$tmp/feed"
"$tmp/chorale" < "$tmp/feed"
python verify.py
