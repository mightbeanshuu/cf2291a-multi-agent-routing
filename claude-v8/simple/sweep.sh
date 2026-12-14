#!/bin/bash
# usage: VAR=.. sweep.sh TAG  -> runs subset, prints per-test diff vs v14m and sum
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/simple
TAG=$1; SUB=${SUB:-"t01 t03 t10 t12 t15 t18"}
./run_sa.sh $TAG $SUB > /dev/null 2>&1
tot=0
for t in $SUB; do a=$(awk '{print $2}' out_$TAG/$t.res); b=$(awk '{print $2}' out_v14m/$t.res); echo "$t $a $b"; done | awk -v tag=$TAG '{d=$2-$3; s+=d; printf "%s:%+.3f ",$1,d} END{printf " | %s SUMDIFF %+.3f\n",tag,s}'
