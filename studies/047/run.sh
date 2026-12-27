set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for p in action context cut chorale; do
    g++ -O3 -std=c++17 "$p.cpp" -o "$tmp/$p"
done
"$tmp/action"
"$tmp/context"
"$tmp/cut"
python ../043/feed.py > "$tmp/input"
"$tmp/chorale" < "$tmp/input"
for f in chorale.csv chorale_ttl.csv; do
    grep -v ',active,' "$f" | cmp - ../046/"$f"
done
python verify.py
