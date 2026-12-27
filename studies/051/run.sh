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
python3 ../043/feed.py > "$tmp/feed"
"$tmp/chorale" < "$tmp/feed"
"$tmp/chorale" rows < "$tmp/feed"
(cd field && "$tmp/measure" && python3 verify.py)
