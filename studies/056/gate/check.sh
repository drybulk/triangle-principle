set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD" OPENBLAS_NUM_THREADS=1
for a in pin cueConfirm missConfirm absentConfirm;do for s in ON OFF;do echo "$a$s";done;done | xargs -P4 -I{} sh -c 'python -m madang.check mind56:{} --json {}.json > {}.log'
python gates.py
