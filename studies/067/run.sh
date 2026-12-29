set -eu
cd "$(dirname "$0")"
mkdir -p tmp
python3 ../066/expand.py
for src in hub test; do
  g++ -O3 -std=c++17 "$src.cpp" -o "tmp/$src"
done
tmp/hub >hub.csv
tmp/test >gate.csv
python3 verify.py
