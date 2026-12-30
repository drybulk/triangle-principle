set -eu
cd "$(dirname "$0")"
mkdir -p tmp
for s in test experience audit reverse guard; do
 g++ -O3 -std=c++17 "$s.cpp" -o "tmp/$s"
 p=$s
 if [ "$s" = test ]; then p=runs; fi
 "tmp/$s" > "$p.csv"
done
python3 verify.py
