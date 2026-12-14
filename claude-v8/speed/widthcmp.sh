#!/bin/bash
# widthcmp.sh SRC.cpp: normal 4.75 s runs (harness diag build, -O2), base m.cpp and SRC side by side;
# prints achieved average beam width per round (FBW rd Wcap Wavg secs) and final score for both
SRC=$(realpath $1); cd "$(dirname "$0")"; T=${T:-"t01 t03 t05 t10 t15 t19"}
b(){ python3 harness.py $1 $2.h.cpp && c++ -O2 -std=c++17 -w -o $2.nm $2.h.cpp; }
[ -f m.nm -a m.nm -nt m.cpp ] || b m.cpp m; N=$(basename $SRC .cpp); b $SRC $N || exit 1
for t in $T; do ./m.nm < ../../benchmarks/mirror7/$t.in 2>$N.wm.err >/dev/null & ./$N.nm < ../../benchmarks/mirror7/$t.in 2>$N.wn.err >/dev/null; wait
 echo "$t base: $(grep FBW $N.wm.err | awk '{printf "r%s W=%s ",$2,$4}') $(grep -o '"score":[0-9.]*' $N.wm.err) | new: $(grep FBW $N.wn.err | awk '{printf "r%s W=%s ",$2,$4}') $(grep -o '"score":[0-9.]*' $N.wn.err)"; done
