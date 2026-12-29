set -eu
cd "$(dirname "$0")"
export OPENBLAS_NUM_THREADS=1 PYTHONPATH="$PWD:$MADANG:$PWD/../060"
mkdir -p tmp
python expand.py
for t in guard audit rect music flip; do g++ -O3 -std=c++17 "$t.cpp" -o tmp/$t;done
tmp/guard >guard.csv
tmp/audit >audit.csv
tmp/flip >flip.csv
python ../043/feed.py >tmp/score
tmp/music <tmp/score >music.csv
bash grid.sh
tmp/rect >rect.csv
if [ "${1:-all}" = all ];then
 (cd "$MADANG" && sha256sum -c -) <../053/tier/sources.sha256 >tmp/hash
 g++ -std=c++17 -shared -fPIC -O3 ../060/graph.cpp -o ../060/graph.so
 g++ -std=c++17 -shared -fPIC -O3 bridge.cpp -o tmp/fold.so
 bash gate.sh
 python wrapper.py
fi
python summary.py
