set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD/../../052/gate" OPENBLAS_NUM_THREADS=1
python replay.py
g++ -O3 -std=c++17 controls.cpp -o /tmp/controls53
/tmp/controls53
python diagnose.py
python score.py
python alias.py
