set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD" OPENBLAS_NUM_THREADS=1
(cd "$MADANG" && sha256sum -c -) < ../../053/tier/sources.sha256
bash launch.sh
bash check.sh
python finish.py
g++ -O3 -std=c++17 links.cpp -o /tmp/links54
/tmp/links54
g++ -O3 -std=c++17 -shared -fPIC force.cpp -o force.so
python pulse.py
python probe54.py
python vision.py
python allfood.py
python verify.py
