#!/bin/bash
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/prune
i=$1;tg=$2;K=$3;o=tr/g_${i}_${tg}_$K.out
ROUTE_FORCEK=$K ROUTE_FIXW=3000 ROUTE_TARGET=best/$tg.out ./instf < inst/$i.in > $o 2>/dev/null
echo "$i $tg $K $(../../bin/local_scorer inst/$i.in $o | tail -1 | grep -o '[0-9.]*$')"
