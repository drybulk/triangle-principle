set -eu
cd "$(dirname "$0")"
export OPENBLAS_NUM_THREADS=1
bash compile.sh
python report.py
bash proof.sh
bash base.sh
if [ "${1:-all}" = all ];then
 export PYTHONPATH="$MADANG:$PWD/../060:$PWD"
 (cd "$MADANG" && sha256sum -c -) <../053/tier/sources.sha256 >tmp/hash
 g++ -O3 -std=c++17 -shared -fPIC ../060/graph.cpp -o ../060/graph.so
 bash gate.sh
fi
python verify.py
