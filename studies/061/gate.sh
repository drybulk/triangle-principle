set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD/../060:$PWD" OPENBLAS_NUM_THREADS=1
mkdir -p tmp
for m in 0 5 6 7;do for a in missConfirm absentConfirm;do for sig in ON OFF;do echo "M$m$a$sig";done;done;done |xargs -n1 -P3 sh -c 'python -m madang.check mind60:$1 --json tmp/$1.json >tmp/$1.log' run
python - <<'PY'
import json,csv
from pathlib import Path
with open('gate.csv','w') as f:
 w=csv.writer(f,lineterminator='\n')
 paths=sorted(Path('tmp').glob('M*.json'))
 assert len(paths)==16
 for k,p in enumerate(paths):
    d=json.loads(p.read_text())
    assert d.pop("ok") and len(d)==9 and all(v["ok"] for v in d.values())
    assert "grows by 0 bytes" in d["memory"]["what"]
    if not k:w.writerow(["arm",*d])
    w.writerow([p.stem,*[v["what"] for v in d.values()]])
PY
