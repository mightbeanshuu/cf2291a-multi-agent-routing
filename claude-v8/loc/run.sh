#!/bin/bash
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
B=/private/tmp/claude-501/s/186097679983/scratchpad/lb
for i in $(seq -w 1 25); do echo t$i; done | xargs -P 2 -I{} sh -c "$B < benchmarks/mirror7/{}.in > claude-v8/loc/out/{}.out"
echo done
