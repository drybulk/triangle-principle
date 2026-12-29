set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD/../060:$PWD" OPENBLAS_NUM_THREADS=1
mkdir -p raw tmp
(cd "$MADANG" && sha256sum -c -) < ../053/tier/sources.sha256 >tmp/hash
g++ -O3 -std=c++17 -shared -fPIC ../060/graph.cpp -o ../060/graph.so
g++ -O3 -std=c++17 -shared -fPIC ../060/view.cpp -o tmp/view.so
g++ -O3 -std=c++17 phases.cpp -o tmp/phases
g++ -O3 -std=c++17 cross.cpp -o tmp/cross
if test "${1:-all}" = all;then
  bash gate.sh
  printf '%s\n' 3 4 5 | xargs -P3 -n1 python recover.py >tmp/progress
fi
printf '%s\n' 3 4 5|xargs -P3 -n1 python approach.py
python scenes.py multi
python invariant.py
for m in 6 7;do
 tmp/phases $m
 tmp/cross $m 1 >tmp/$m.single
 tmp/cross $m 4 >tmp/$m.multi
done
bash check_live.sh
python encounter.py
g++ -O3 -std=c++17 cycle.cpp -o tmp/cycle
tmp/cycle >cycle.csv
python report.py
python contrast.py
g++ -std=c++17 -O3 previous.cpp -o tmp/previous
tmp/previous >previous.csv
g++ -std=c++17 -O3 pair.cpp -o tmp/pair
tmp/pair >pair.csv
