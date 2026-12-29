set -eu
for t in audit guard music; do g++ -std=c++17 -O3 $t.cpp -o tmp/$t; done
tmp/guard
tmp/audit >audit.csv
python ../043/feed.py >tmp/score
tmp/music <tmp/score >music.csv
bash suite.sh
