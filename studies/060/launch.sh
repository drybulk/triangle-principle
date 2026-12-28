set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD" OPENBLAS_NUM_THREADS=1
mkdir -p raw tmp
(cd "$MADANG" && sha256sum -c -) < ../053/tier/sources.sha256 >tmp/hash
g++ -O3 -std=c++17 -shared -fPIC graph.cpp -o graph.so
printf "%s\n" 3 4 5 | xargs -P3 -n1 python live.py >tmp/progress
