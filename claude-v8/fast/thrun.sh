#!/bin/bash
# thrun.sh SECONDS THREADS fxargs... : run fx.py (median of reps) while a cache thrasher runs beside it (memory-bound proxy).
# The thrasher (thrash.cpp) does random read-modify-writes over 256 MB per thread and exits by itself after SECONDS.
D=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fast
[ -x $D/bin/thr ] || clang++ -O2 -std=c++17 $D/thrash.cpp -o $D/bin/thr
sec=$1; th=$2; shift 2
$D/bin/thr 256 $sec $th 2>/dev/null &
tp=$!
sleep 1
cd $D && FXMED=1 ./fx.py "$@" 2>&1 | cut -c1-210 | tail -12
kill $tp 2>/dev/null
