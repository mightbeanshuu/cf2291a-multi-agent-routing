#!/bin/bash
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
while pgrep -f claude-v8/lsx/bin/lsx >/dev/null; do sleep 2; done
for i in t01a t17a s10a; do for s in 1; do echo "wide.1 $i s$s $(claude-v8/edge/run1.sh claude-v8/edge/bins/wide benchmarks/lp16/$i.in $s 0.1 claude-v8/edge/ord/$i.w1.$s)"; done; done > claude-v8/edge/step1d.txt
