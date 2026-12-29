set -eu
cd "$(dirname "$0")"
mkdir -p tmp
g++ -O3 -std=c++17 ../064/music.cpp -o tmp/music
python ../043/feed.py >tmp/score
tmp/music <tmp/score >tmp/music.csv
cmp tmp/music.csv ../064/music.csv
sha256sum ../060/policy.hpp ../060/graph.cpp ../060/mind60.py tmp/music.csv >base.sha256
