set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for name in read hub minimum; do
 g++ -O3 -std=c++17 "$name.cpp" -o "$tmp/$name"
done
"$tmp/read"
"$tmp/hub"
echo mode,start,budget,end_states,clean,path,strict,strict_path,fixed,fixed_path >minimum.csv
"$tmp/minimum" 3 0 Ponly >>minimum.csv
"$tmp/minimum" 3 92 Ponly >>minimum.csv
g++ -O3 -std=c++17 single.cpp -o "$tmp/single"
"$tmp/single"
g++ -O3 -std=c++17 pair.cpp -o "$tmp/pair"
"$tmp/pair"
