#!/bin/bash
# mk.sh NAME [-Dflags]  : build bin/NAME from k1w.cpp (working source with FBFIX/FBDIAG instrumentation)
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fast
N=$1;shift
clang++ -std=c++17 -O2 "$@" k1w.cpp -o bin/$N 2>&1 | grep -E "error" ; true
