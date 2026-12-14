#!/bin/bash
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fbx
P=claude-v8/fbx
echo "base" > c2a.txt; ./psweep.sh lp16 $P/c2a.txt "4 5 6"
printf 'rf3 -DR0F0=0.3\nl213 -DFBLAM2=1.3\n' > c2b.txt; ./psweep.sh lp16 $P/c2b.txt "3 4 5 6"
printf 'rf3l213 -DR0F0=0.3 -DFBLAM2=1.3\n' > c2c.txt; ./psweep.sh lp16 $P/c2c.txt "1 2 3 4"
printf 'rf2 -DR0F0=0.2\nrf4 -DR0F0=0.4\nl216 -DFBLAM2=1.6\n' > c2d.txt; ./psweep.sh lp16 $P/c2d.txt "1 2"
printf 'plb1 -DPLB0=1.0\nplb10 -DPLB0=10.0\nplb50 -DPLB0=50.0\n' > c2e.txt; SRC=claude-v8/fbx/k1p4.cpp ./psweep.sh lp16 $P/c2e.txt "1 2"
