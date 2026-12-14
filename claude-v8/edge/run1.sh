#!/bin/bash
# run1.sh BIN INST SEED CLOCK OUTFILE [ENV=VAL ...] -> prints score ; keeps OUTFILE
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing; cd $ROOT
bin=$1;inst=$2;seed=$3;clk=$4;out=$5;shift 5
env "$@" ROUTE_SEED=$seed ROUTE_CLOCK=$clk $bin < $inst > $out 2>/dev/null
./bin/local_scorer $inst $out 2>&1 | tail -1
