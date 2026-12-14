#!/bin/bash
# one.sh_wrap BIN OUTDIR CLOCK SEED INFILE   (argument order for xargs: the instance comes last)
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
t=$(basename $5 .in); ROUTE_SEED=${4:-1} ROUTE_CLOCK=$3 $1 < $5 > $2/$t.out 2>/dev/null; echo "$t $(./bin/local_scorer $5 $2/$t.out 2>&1 | tail -1)"
