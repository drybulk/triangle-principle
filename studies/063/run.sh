set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD/../060:$PWD" OPENBLAS_NUM_THREADS=1
mkdir -p tmp ../061/tmp
(cd "$MADANG" && sha256sum -c -) <../053/tier/sources.sha256 >tmp/hash
g++ -O3 -std=c++17 -shared -fPIC ../060/graph.cpp -o ../060/graph.so
g++ -O3 -std=c++17 -shared -fPIC ../060/view.cpp -o ../061/tmp/view.so
for name in minimal sole short audit;do g++ -O3 -std=c++17 "$name.cpp" -o tmp/$name;done
tmp/minimal >minimal.csv
tmp/sole >sole.csv
tmp/short >short.csv
for m in 6 7;do tmp/audit $m;done
python summarize.py
bash chain.sh
(cd ../061 && python invariant.py)
cp ../061/invariant.csv invariant.csv
if [ "${1:-all}" = all ]; then bash gate.sh; fi
