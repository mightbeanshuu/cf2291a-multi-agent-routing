#!/bin/zsh
# nxt5_v15.sh R : harvest/nxt5.sh on the v15 base (fine-tune round fR = banked table + redrawn tests via rnd5.py / ann5.py).
# Same draws, same log/fR.json, same output releases/harvest/fR.cpp; only the base/generator/minifier differ (mk15.py).
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/harvest
HV_MAX=65435 python3 ../v15/mk15.py f$1 "fine-tune f$1 (v15 base): banked table + 2 redrawn tests" $(python3 rnd5.py $1 4) $(python3 ann5.py $1)
