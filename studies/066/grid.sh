set -eu
g++ -std=c++17 -O3 trial.cpp -o tmp/trial
for k in 0 1 2;do for m in 6 7;do for law in missConfirm absentConfirm;do echo "$m $law $k";done;done;done|xargs -n3 -P6 tmp/trial
