set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD" OPENBLAS_NUM_THREADS=1
python probe.py
bash guard.sh
python score60.py
python verify.py
(cd "$MADANG" && sha256sum -c -) < ../053/tier/sources.sha256 > tmp/final_hash
cmp tmp/hash tmp/final_hash
g++ -std=c++17 -O3 -shared -fPIC view.cpp -o tmp/view.so
python boundary.py
g++ -O3 -std=c++17 exception.cpp -o tmp/exception
tmp/exception
