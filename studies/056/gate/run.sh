set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$MADANG:$PWD" OPENBLAS_NUM_THREADS=1
for k in ${@:-multi both};do
 flag=
 if [ "$k" = both ];then flag=-DBOTH;fi
 g++ -std=c++17 -O3 -shared -fPIC $flag graph.cpp -o graph.so
 bash check.sh
 mv gate.csv gate-$k.csv
 python guard.py
 mv guard.csv guard-$k.csv
done
