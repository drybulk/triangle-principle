set -eu
cd "$(dirname "$0")"
mkdir -p tmp
sed "s/{0,1,2,3,7,8}/{4}/" ../074/audit.cpp > tmp/prior.cpp
g++ -I../074 -O3 -std=c++17 tmp/prior.cpp -o tmp/prior
tmp/prior >tmp/prior.csv
for s in guard reverse test audit;do
 g++ -std=c++17 -O3 "$s.cpp" -o "tmp/$s"
 "tmp/$s" >"$s.csv"
done
python3 verify.py
