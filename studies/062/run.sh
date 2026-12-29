set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD/../060:$PWD" OPENBLAS_NUM_THREADS=1
mkdir -p tmp ../061/tmp
(cd "$MADANG" && sha256sum -c -) <../053/tier/sources.sha256 >tmp/hash
g++ -O3 -std=c++17 -shared -fPIC ../060/graph.cpp -o ../060/graph.so
g++ -O3 -std=c++17 -shared -fPIC ../060/view.cpp -o ../061/tmp/view.so
g++ -O3 -std=c++17 -shared -fPIC traces.cpp -o tmp/traces.so
python traces.py
g++ -O3 -std=c++17 audit.cpp -o tmp/audit
for m in 6 7;do tmp/audit "$m";done
g++ -O3 -std=c++17 contact.cpp -o tmp/contact
tmp/contact >contact.csv
python count.py
(cd ../061 && python invariant.py)
cp ../061/invariant.csv invariant.csv
bash gate.sh
