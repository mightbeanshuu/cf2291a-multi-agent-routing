#!/bin/bash
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
for i in $(seq -w 1 25); do f=benchmarks/mirror9/t$i.in
 for cfg in "2500 1.0" "1250 0.98" "1250 1.02" "600 0.97" "600 0.99" "600 1.01" "600 1.03"; do set -- $cfg
  /usr/bin/time -p env GMUL=$2 claude-v8/slot/pg$1 < $f > /tmp/port.ord 2>/tmp/port.t
  echo "t$i W$1 g$2 $(./bin/local_scorer $f /tmp/port.ord|tail -1|awk '{print $2}') $(grep user /tmp/port.t|awk '{print $2}')"
 done; done
