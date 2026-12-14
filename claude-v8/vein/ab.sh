#!/bin/bash
# paired A/B: champion on the original vs on Thm-10-charged S (kappa), scored on the ORIGINAL instance
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
SET=${SET:-lps12}; KS=${KS:-"0 0.25 0.5 1"}; SEEDS=${SEEDS:-"1 2"}
for f in benchmarks/$SET/*.in; do b=$(basename $f .in)
 for k in $KS; do [ "$k" = 0 ] || [ -f claude-v8/vein/ab/$b.k$k.in ] || claude-v8/vein/chg $f claude-v8/vein/ab/$b.k$k.in $k; done
 for s in $SEEDS; do for k in $KS; do
  in=$f; [ "$k" = 0 ] || in=claude-v8/vein/ab/$b.k$k.in
  ROUTE_SEED=$s ROUTE_CLOCK=2.55 claude-v8/frag/bin/k1clk < $in > claude-v8/vein/ab/$b.s$s.k$k.ord 2>/dev/null
  echo "$SET $b seed $s kappa $k $(./bin/local_scorer $f claude-v8/vein/ab/$b.s$s.k$k.ord | tail -1 | awk '{print $2}')"
 done; done; done
