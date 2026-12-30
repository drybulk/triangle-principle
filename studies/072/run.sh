set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$PWD:$MADANG:$PWD/../060" OPENBLAS_NUM_THREADS=1
cmp base.hpp ../069/base.hpp
bash run1.sh
for t in guard reuse music;do g++ -O3 -std=c++17 $t.cpp -o tmp/$t;done
tmp/guard
tmp/reuse <tmp/notes >reuse.csv
bash trace.sh
python ../043/feed.py >tmp/score
tmp/music <tmp/score >music.csv
bash suite.sh
python verify.py
