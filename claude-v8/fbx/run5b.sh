#!/bin/bash
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
for s in 13 14 15 16 17 18; do for c in l213 base; do claude-v8/fbx/tune.sh lp16 $s $c </dev/null >> claude-v8/fbx/res_il_lp16.txt; done; done
for s in 4 5 6 7; do for c in base l213; do claude-v8/fbx/tune.sh m9s $s $c </dev/null >> claude-v8/fbx/res_il_m9s.txt; done; done
