set -eu
cd "$(dirname "$0")"
mkdir -p tmp
g++ -O3 -std=c++17 chain.cpp -o tmp/chain
awk -F, '$5==1 && $9==1 && $21=="C"{print $1"-"$2,$7,$3}' ../062/traces.csv | tmp/chain >chain.csv
test "$(wc -l <chain.csv)" -eq 133
test "$(wc -l <chain_paths.csv)" -eq 10
awk -F, 'NR>1 {n+=$8; if($10>=0){k++; if($10==14791 && $11==2 && $12==1)correct++}} END {exit !(n==2 && k==1 && correct==1)}' chain_paths.csv
