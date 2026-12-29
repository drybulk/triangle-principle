set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$PWD:$MADANG:$PWD/../060" OPENBLAS_NUM_THREADS=1
bash run1.sh
bash run2.sh
python verify.py
