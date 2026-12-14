#!/bin/bash
# hyb.sh BEAMSEC LSSEC T0 : stdin instance -> v14a1 beam (ROUTE_SECONDS=BEAMSEC) then fc LS from it
D=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/clu2
t=$(mktemp /private/tmp/claude-501/s/186097679983/scratchpad/hybXXXX); cat > $t.in
ROUTE_NOLS=1 ROUTE_SECONDS=$1 $D/bin/v14a1 < $t.in > $t.b
LS_INIT=$t.b LS_SEC=$2 LS_T0=$3 $D/bin/fc2 < $t.in
rm -f $t $t.in $t.b
