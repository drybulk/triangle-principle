set -eu
: "${MADANG:?Set MADANG to the absolute path of the opus-new-world repository}"
export PYTHONPATH="$MADANG:${PYTHONPATH:-}"
export OPENBLAS_NUM_THREADS=1
g++ -std=c++17 -O3 -shared -fPIC graph.cpp -o graph.so
for cls in World47 Pin47 Active47; do
    python -m madang.check "tri47:$cls" --json "$cls.json"
done
python audit.py
