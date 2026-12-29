set -eu
cd "$(dirname "$0")"
mkdir -p tmp
export OPENBLAS_NUM_THREADS=1
python ../066/expand.py
for t in audit test guard slot; do
  g++ -I. -O3 -std=c++17 "$t.cpp" -o tmp/$t
done
tmp/audit >audit.csv
tmp/test >runs.csv
tmp/guard
tmp/slot >slot.csv
python verify.py
if [ "${1:-full}" = full ]; then
  export PYTHONPATH="$PWD:$MADANG:$PWD/../060"
  g++ -std=c++17 -O3 music.cpp -o tmp/music
  python ../043/feed.py >tmp/score
  tmp/music <tmp/score >music.csv
  tmp/music obs <tmp/score >compact.csv
  g++ -std=c++17 -O3 bundles.cpp -o tmp/bundles
  python bundles.py >tmp/bundles.input
  tmp/bundles <tmp/bundles.input >bundles.csv
  bash suite.sh
  python verify.py full
fi
