set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
g++ -std=c++17 -O3 -shared -fPIC live.cpp -o "$tmp/live.so"
export OPENBLAS_NUM_THREADS=1
for arm in sole cue miss absent; do
    python3 live.py "$tmp/live.so" "$arm"
done
