#!/bin/bash
# build_final.sh : regenerate the final sources from k1t_orig.cpp with patches.py, strip instrumentation, build verification + release binaries.
# Also replays the lean chain onto the current claude-v8/sp11/k1t.cpp (read only) -> k1f_cur.cpp.
set -e
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fast
LEAN="inst p1 p3 dt ht pd ff sc pz2"; MID="inst p1 p3 dt ht pg ff sc pz2"; FAST="inst p1 p2 p3 dt ht ff sc pz2"
python3 patches.py k1t_orig.cpp k1w.cpp $LEAN
python3 patches.py k1t_orig.cpp k1w_mid.cpp $MID
python3 patches.py k1t_orig.cpp k1w_fast.cpp $FAST
./rel.sh k1w.cpp k1f.cpp; ./rel.sh k1w_mid.cpp k1f_mid.cpp; ./rel.sh k1w_fast.cpp k1f_fast.cpp
cp ../sp11/k1t.cpp k1t_cur.cpp
python3 patches.py k1t_cur.cpp k1w_cur_base.cpp upre inst upost
python3 patches.py k1t_cur.cpp k1w_cur.cpp upre $LEAN upost
./rel.sh k1w_cur.cpp k1f_cur.cpp
for v in "" _mid _fast _cur; do
  clang++ -std=c++17 -O2 -DFBFIX=1500 k1w$v.cpp -o bin/h${v#_}; clang++ -std=c++17 -O2 k1f$v.cpp -o bin/r${v#_}
done
mv bin/h bin/hlean; mv bin/r bin/rlean
clang++ -std=c++17 -O2 -DFBFIX=1500 k1w_cur_base.cpp -o bin/cbase
clang++ -std=c++17 -O2 -DFBFIX=1500 k1w_base.cpp -o bin/b15
wc -c k1t_orig.cpp k1f.cpp k1f_mid.cpp k1f_fast.cpp k1t_cur.cpp k1f_cur.cpp
