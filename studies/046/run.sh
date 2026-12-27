set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
g++ -std=c++17 -O3 probe.cpp -o "$tmp/probe"
g++ -std=c++17 -O3 chorale.cpp -o "$tmp/chorale"
python ../043/feed.py > "$tmp/feed"
"$tmp/chorale" < "$tmp/feed"
"$tmp/probe"
python report.py
