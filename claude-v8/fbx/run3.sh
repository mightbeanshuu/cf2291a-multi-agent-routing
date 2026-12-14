#!/bin/bash
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fbx
P=claude-v8/fbx
printf 'base\nl213 -DFBLAM2=1.3\nrf3 -DR0F0=0.3\n' > c3.txt
for set in lp9 m9s sp11; do ./psweep.sh $set $P/c3.txt "1 2 3"; done
