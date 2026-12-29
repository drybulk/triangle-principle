set -eu
(cd "$MADANG" && sha256sum -c -) <../053/tier/sources.sha256 >tmp/hash
g++ -std=c++17 -shared -fPIC -O3 ../060/graph.cpp -o ../060/graph.so
g++ -std=c++17 -shared -fPIC -O3 bridge.cpp -o tmp/fold.so
bash gate.sh
python wrapper.py
