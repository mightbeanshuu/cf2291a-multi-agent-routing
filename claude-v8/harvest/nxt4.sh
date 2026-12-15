#!/bin/zsh
# nxt.sh R : build exploration round R (rnd4.py beam draws + staged/fresh annealer seeds from ann4.py)
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/harvest
HV_MAX=65435 python3 mk.py h$1 "harvest h$1: exploration round $1" $(python3 rnd4.py $1) $(python3 ann4.py $1)
