set -eu
cd "$(dirname "$0")"
mkdir -p tmp
export OPENBLAS_NUM_THREADS=1 PYTHONPATH="$PWD:$MADANG:$PWD/../060"
(cd "$MADANG" && sha256sum -c -) <../053/tier/sources.sha256 >tmp/hash
g++ -std=c++17 -O3 -fPIC -shared ../060/graph.cpp -o ../060/graph.so
g++ -std=c++17 -O3 -fPIC -shared bridge.cpp -o tmp/policy.so
for name in music field follow;do g++ -std=c++17 -O3 "$name.cpp" -o tmp/$name;done
python ../043/feed.py >tmp/score
tmp/music <tmp/score >music.csv
tmp/field
tmp/follow
python invariant.py
if [ "${1:-all}" = all ]; then bash gate.sh; fi
python summary.py
