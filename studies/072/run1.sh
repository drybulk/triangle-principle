set -eu
mkdir -p tmp
python ../066/expand.py
python bundles.py >tmp/notes
for x in mixed bundles field; do g++ -O3 -std=c++17 $x.cpp -o tmp/$x; done
tmp/field >field.csv
tmp/bundles <tmp/notes >bundles.csv &
pid=$!
tmp/mixed >mixed.csv
wait $pid
python sum.py >/dev/null
