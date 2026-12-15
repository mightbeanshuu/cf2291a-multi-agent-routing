#!/bin/bash
# go.sh TAG "ENV..." BIN [seeds] : six target tests, calibrated clock, appends to res.txt
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/sa2
M=../../benchmarks/mirror7; export ROUTE_CLOCK=2.55 LS_SEC=4.75
SEEDS=${4:-"1 2"}
python3 run.py "$1=env $2 $3" -s $SEEDS -f $M/t01.in $M/t14.in $M/t03.in $M/t17.in $M/t18.in $M/t10.in > /dev/null
python3 cmp.py $1
