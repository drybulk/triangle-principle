set -eu -o pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for src in natural order audit mask rescue chorale field/measure; do
    g++ -O3 -std=c++17 "$src.cpp" -o "$tmp/${src##*/}"
done
for src in natural order audit mask rescue; do "$tmp/$src"; done
python3 check.py
python3 ../043/feed.py | "$tmp/chorale"
(cd field && "$tmp/measure" && python3 verify.py)
