#!/bin/bash
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/sa2
M=../../benchmarks/mirror7; export ROUTE_CLOCK=$4 LS_SEC=4.75
python3 run.py "$1=env $2 $3" -s 1 2 -f $M/t01.in $M/t14.in $M/t03.in $M/t17.in $M/t18.in $M/t10.in > /dev/null
python3 cmp.py $1
