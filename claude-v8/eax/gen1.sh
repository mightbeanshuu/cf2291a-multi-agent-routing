#!/bin/bash
# gen1.sh INST(lpd10/t01a) KIND ARG  -> par/<tag>/<kind><arg>.out
R=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing; D=$R/claude-v8/eax
I=$1; tag=$(echo $I | tr / _); mkdir -p $D/par/$tag
case $2 in
 b) ROUTE_SECONDS=$3 $D/base < $R/benchmarks/$I.in > $D/par/$tag/b$3.out 2>/dev/null ;;
 s) ROUTE_SEED=$3 $D/base < $R/benchmarks/$I.in > $D/par/$tag/s$3.out 2>/dev/null ;;
 i) $D/ils 4.6 $3 < $R/benchmarks/$I.in > $D/par/$tag/i$3.out 2>/dev/null ;;
esac
