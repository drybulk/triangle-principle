set -eu
mkdir -p tmp
g++ -std=c++17 -O3 world.cpp -o tmp/world
for m in 6 7;do for law in missConfirm absentConfirm;do echo "$m $law";done;done|xargs -n2 -P4 tmp/world
