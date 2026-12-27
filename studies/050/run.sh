set -eu -o pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for src in natural case order chorale field/measure; do
    g++ -O3 -std=c++17 "$src.cpp" -o "$tmp/${src##*/}"
done
"$tmp/natural"
"$tmp/case"
"$tmp/order"
python3 check.py
python3 ../043/feed.py | "$tmp/chorale"
(cd field && "$tmp/measure" live cue miss absent && python3 verify.py)
