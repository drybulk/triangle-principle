set -eu
cd "$(dirname "$0")"
g++ -O3 -std=c++17 ../060/guard.cpp -o tmp/guard
head -1 ../060/guard.csv >guard.csv
for name in M6absentConfirmON-4 M7absentConfirmON-3; do
 tmp/guard "$name" >>guard.csv
 grep -F "$(tail -1 guard.csv)" ../060/guard.csv
done
g++ -std=c++17 -O1 minimal.cpp -o tmp/minimal
tmp/minimal
