#!/bin/bash
f=$1;b=$(basename $f);o=/private/tmp/claude-501/s/186097679983/scratchpad/v_$b.out
ROUTE_SECONDS=1 /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/releases/$VB/sol < $f > $o 2>/dev/null
echo "$b $(/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer $f $o | tail -1)"
