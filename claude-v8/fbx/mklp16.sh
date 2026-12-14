#!/bin/bash
# mklp16.sh [MAXDIFF] : build benchmarks/lp16 = 8 sources x 2 generator seeds with local precedence edges
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
mf=${1:-0.25}
gen(){ python3 claude-v8/fbx/gen_locprec2.py $1 benchmarks/lp16/$2 $3 $4 $mf 0.90; }
for t in t01 t03 t14 t15 t17; do gen benchmarks/m9s/$t.in ${t}a.in 0.25 11; gen benchmarks/m9s/$t.in ${t}b.in 0.30 12; done
for t in 10 23; do gen benchmarks/sp11/t$t.in s${t}a.in 0.25 11; gen benchmarks/sp11/t$t.in s${t}b.in 0.30 12; done
gen benchmarks/clu11/t06.in c06a.in 0.25 11; gen benchmarks/clu11/t06.in c06b.in 0.30 12
