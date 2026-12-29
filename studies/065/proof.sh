set -eu
for p in guards case witness parity;do g++ -std=c++17 -O3 $p.cpp -o tmp/$p;done
tmp/guards >guard.csv
tmp/case >case.csv
tmp/witness >minimal.csv
tmp/parity >parity.csv
