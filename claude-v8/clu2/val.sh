#!/bin/bash
# val.sh BIN INST -> "inst score" (ROUTE_SECONDS=1)
P=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
o=$(mktemp /private/tmp/claude-501/s/186097679983/scratchpad/valXXXX)
ROUTE_SECONDS=1 $1 < $2 > $o 2>/dev/null
echo "$2 $($P/bin/local_scorer $2 $o 2>&1 | tail -1)"; rm -f $o
