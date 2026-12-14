#!/bin/bash
# interleaved A/A/B/B: per seed run base, baseB (identical binary), l213, rf3 back to back; results -> res_il_SET.txt
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
for s in 7 8 9 10 11 12; do for c in base l213 baseB rf3; do claude-v8/fbx/tune.sh lp16 $s $c </dev/null >> claude-v8/fbx/res_il_lp16.txt; done; done
for s in 4 5 6 7; do for c in base rf3 baseB; do claude-v8/fbx/tune.sh sp11 $s $c </dev/null >> claude-v8/fbx/res_il_sp11.txt; done; done
