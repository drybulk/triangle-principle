set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
python feed.py > "$tmp/stream"
g++ -std=c++17 -O3 engine.cpp -o "$tmp/engine"
"$tmp/engine" < "$tmp/stream"
python report.py
python check.py
python proxy.py
python period.py
python gate.py
python phase.py
python case34.py
