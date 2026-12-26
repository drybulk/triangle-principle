set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
g++ -std=c++17 -O3 scan.cpp -o "$tmp/scan"
python feed.py > "$tmp/feed"
"$tmp/scan" < "$tmp/feed"
python report.py
python verify.py
python case10.py
python mini.py
python chain.py
python case1.py
