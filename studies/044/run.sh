set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
g++ -std=c++17 -O3 run.cpp -o "$tmp/run"
python ../043/feed.py > "$tmp/feed"
"$tmp/run" < "$tmp/feed"
python report.py
python mini.py
python verify.py
python case.py
