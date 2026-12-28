set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD" OPENBLAS_NUM_THREADS=1
(cd "$MADANG" && sha256sum -c -) < ../053/tier/sources.sha256
g++ -O3 -std=c++17 audit.cpp -o /tmp/a55
/tmp/a55
(cd vision && python audit.py)
cd tier
g++ -std=c++17 -O3 unit.cpp -o /tmp/u55
/tmp/u55
g++ -std=c++17 -O3 -shared -fPIC graph.cpp -o graph.so
bash check.sh
python guard.py
python frozen.py
