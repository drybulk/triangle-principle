set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD/../060:$PWD" OPENBLAS_NUM_THREADS=1
mkdir -p tmp
for k in 3;do for m in 6 7;do for a in missConfirm absentConfirm;do echo "K${k}M${m}${a}";done;done;done |xargs -n1 -P4 sh -c 'python -m madang.check mind68:$1 --json tmp/$1.json >tmp/$1.log' run
python - <<'PY'
import json,csv
from pathlib import Path
with open('madang.csv','w') as f:
 w=csv.writer(f,lineterminator='\n')
 paths=sorted(Path('tmp').glob('K*.json'))
 assert len(paths)==4
 for k,p in enumerate(paths):
    d=json.loads(p.read_text())
    assert d.pop("ok") and len(d)==9 and all(v["ok"] for v in d.values())
    assert "grows by 0 bytes" in d["memory"]["what"]
    if not k:w.writerow(["arm",*d])
    w.writerow([p.stem,*[v["what"] for v in d.values()]])
PY
