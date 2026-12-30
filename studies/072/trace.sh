set -eu
mkdir -p ../071/tmp
cp tmp/wide.hpp ../071/tmp/wide.hpp
g++ -O3 -std=c++17 -DPRIOR trace.cpp -o tmp/prior
tmp/prior >prior.csv
g++ -O3 -std=c++17 trace.cpp -o tmp/trace
tmp/trace >tmp/events
python trace.py
