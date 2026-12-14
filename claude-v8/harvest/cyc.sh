#!/bin/zsh
# cyc.sh N ID "proto" : record round hN, then build round h(N+1) with the pragma patch
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/harvest
python3 rec.py h$1 $2 "$3" | head -1
./nxt.sh $(($1+1)) | tail -1
python3 pp.py ../../releases/harvest/h$(($1+1)).cpp
