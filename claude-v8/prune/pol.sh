#!/bin/bash
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/prune
i=$1;b=$2;o=best/${i}_pol.out
CS_INIT=best/$b.out CS_LIMIT=15 CS_T0=0.05 CS_T1=0.003 CS_WC0=1.0 CS_SEED=7 ../cs < inst/$i.in > $o 2>/dev/null
echo "$i from $b: $(../../bin/local_scorer inst/$i.in best/$b.out | tail -1 | grep -o '[0-9.]*$') -> $(../../bin/local_scorer inst/$i.in $o | tail -1 | grep -o '[0-9.]*$')"
