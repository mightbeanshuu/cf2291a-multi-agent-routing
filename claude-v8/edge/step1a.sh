#!/bin/bash
# baseline seeds 1..8 at judge budget for 3 instances; 2 in parallel; keep outputs ord/INST.b.SEED
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
E=claude-v8/edge
for i in t01a t17a s10a; do for s in 1 2 3 4 5 6 7 8; do echo "$i $s"; done; done | xargs -P 2 -L 1 bash -c 'echo "base $0 s$1 $(claude-v8/edge/run1.sh claude-v8/edge/bins/base benchmarks/lp16/$0.in $1 2.55 claude-v8/edge/ord/$0.b.$1)"' > $E/step1a.txt
