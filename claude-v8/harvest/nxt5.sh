#!/bin/zsh
# nxt5.sh R : fine-tune round fR = banked table + 2 tests re-drawn (rnd5.py) ; clustered rows banked (ann5.py)
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/harvest
HV_MAX=65435 python3 mk.py f$1 "fine-tune f$1: banked table + 2 redrawn tests" $(python3 rnd5.py $1 4) $(python3 ann5.py $1)
