#!/bin/zsh
# nxt6.sh R (17 Dec, user target top 20): FULL exploration round eR = every pinned beam test gets an rnd4 draw (staged switch / local mutation
# around its BANKED best) + clustered drawn (ann4). e1/e2 were built by a broken version (rnd5 K=18 crashed silently -> base widths, release knobs).
set -e
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/harvest
D=$(python3 rnd4.py $1); A=$(python3 ann4.py $1)
[ -n "$D" ] && [ -n "$A" ] || { echo "empty draw"; exit 1; }
HV_BASE=${HV_BASE:-/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/m7/m7t2_unshort.cpp} HV_MAX=65500 python3 mk.py e$1 "explore e$1: all pinned tests redrawn around banked bests" ${=D} ${=A}
