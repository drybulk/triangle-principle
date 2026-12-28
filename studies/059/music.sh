set -eu
cd "$(dirname "$0")"
mkdir -p tmp
g++ -O3 -std=c++17 chorale.cpp -o tmp/music
python ../043/feed.py | tmp/music > tmp/songs.csv
