set -eu -o pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for src in study test chorale field/replay; do
    g++ -std=c++17 -O3 "$src.cpp" -o "$tmp/${src##*/}"
done
"$tmp/study"
"$tmp/test"
python3 verify.py
python3 ../043/feed.py | "$tmp/chorale"
grep -vE ',(all|replace),' ../047/chorale.csv | cmp - <(grep -vE ',(hit|sole),' chorale.csv)
(cd field && "$tmp/replay" && python3 verify.py)
