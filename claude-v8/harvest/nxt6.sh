#!/bin/zsh
# nxt6.sh R (17 Dec, user target top 20): FULL exploration round eR = every pinned test re-drawn (rnd5 K=18 -> rnd4 draws) + clustered drawn (ann4).
# Shown score of these rounds is expected to be lower; the bank (best.json) collects per-test bests and tab rounds publish the combined table.
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/harvest
HV_MAX=65435 python3 mk.py e$1 "explore e$1: all pinned tests redrawn" $(python3 rnd5.py $1 18 2>/dev/null) $(python3 ann4.py $1)
