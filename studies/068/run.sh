set -eu
cd "$(dirname "$0")"
mkdir -p tmp
export OPENBLAS_NUM_THREADS=1
python ../066/expand.py
for t in test guard; do
  g++ -std=c++17 -O3 "$t.cpp" -o tmp/$t
done
tmp/test >parity.csv
tmp/guard
python verify.py
if [ "${1:-full}" = full ]; then
  export PYTHONPATH="$PWD:$MADANG:$PWD/../060"
  g++ -std=c++17 -O3 music.cpp -o tmp/music
  python ../043/feed.py >tmp/score
  tmp/music <tmp/score >music.csv
  bash suite.sh
  python verify.py full
fi
