#!/bin/bash
# poljob.sh SET CASE STARTFILE OUTFILE SECONDS SEED : v14z annealer+finish from STARTFILE, prints "SET CASE start_score out_score"
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/bat2
S=$1;C=$2;F=$3;O=$4;T=$5;SD=$6;I=../../benchmarks/$S/$C.in
ROUTE_START=$F ROUTE_SECONDS=$T ROUTE_SEED=$SD ./v14z < $I > $O 2>/dev/null
a=$(../../bin/local_scorer $I $F | tail -1 | grep -o '[0-9.]*$'); b=$(../../bin/local_scorer $I $O | tail -1 | grep -o '[0-9.]*$')
echo "$S $C $F $a $b"
