#!/bin/bash
# cdprun.sh TAG D CAP SRC_TAG : corridor DP on SRC_TAG seed-1 orders of the mid-density instances, scores -> res_TAG.txt
TAG=$1; D=$2; CAP=$3; SRC=$4; R=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing; mkdir -p out/$TAG
one(){ t=$1; f=$R/claude-v8/retune/inst/$t.in; [ -f $f ] || f=$R/benchmarks/mirror7/$t.in
 ./cdp $f out/$SRC/${t}_1.out $CAP out/$TAG/${t}_1.out $D 6 >/dev/null 2>&1; echo "$t 1 $($R/bin/local_scorer $f out/$TAG/${t}_1.out | tail -1 | awk '{print $2}')"; }
export -f one; export R TAG D CAP SRC
printf "%s\n" t05 t08 t18 t21 m05_1 m05_2 m08_1 m08_2 m18_1 m18_2 m21_1 m21_2 | xargs -P 2 -I{} bash -c 'one {}' > res_$TAG.txt
