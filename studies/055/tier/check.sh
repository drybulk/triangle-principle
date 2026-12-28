set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD" OPENBLAS_NUM_THREADS=1
for a in pin cueConfirm missConfirm absentConfirm;do for s in ON OFF;do
 python -m madang.check "mind55:$a$s" --json "$a$s.json"
done;done
python gates.py
