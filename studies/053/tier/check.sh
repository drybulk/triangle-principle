set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD/../../052/gate" OPENBLAS_NUM_THREADS=1
for a in Pin CueConfirm MissConfirm AbsentConfirm; do
 python -m madang.check "tri53:$a" --json "$a.json"
done
