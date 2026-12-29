set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD/../060:$PWD" OPENBLAS_NUM_THREADS=1
mkdir -p tmp/checks
for m in 6 7 16 17 26 27;do for sig in ON OFF;do echo "M$m$sig";done;done |xargs -n1 -P5 sh -c 'python -m madang.check mind64:$1 --json tmp/checks/$1.json >tmp/checks/$1.log' run
python - <<'PY'
import json,csv
from pathlib import Path
with open('gate.csv','w') as f:
 w=csv.writer(f,lineterminator='\n')
 paths=sorted(Path('tmp/checks').glob('M*.json'))
 assert len(paths)==12
 for k,p in enumerate(paths):
    d=json.loads(p.read_text())
    assert d.pop("ok") and len(d)==9 and all(v["ok"] for v in d.values())
    assert "grows by 0 bytes" in d["memory"]["what"]
    if not k:w.writerow(["arm",*d])
    w.writerow([p.stem,*[v["what"] for v in d.values()]])
PY
