#!/bin/zsh
S=/private/tmp/claude-501/s/186097679983/scratchpad; R=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
for t in t15a t01a; do f=$R/benchmarks/lpd10/$t.in
 for sec in 1.5 2.5 3.5 4.7; do ROUTE_SECONDS=$sec $S/pf9/base < $f > $S/gx/${t}_b$sec.out 2>/dev/null & 
   $R/claude-v8/ils2/ils 4.6 ${sec%.*} < $f > $S/gx/${t}_i${sec%.*}.out 2>/dev/null; wait; done; done
echo done
