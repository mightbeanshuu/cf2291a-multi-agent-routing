#!/bin/bash
# from-scratch block annealer: fs.sh "ENV..." case1 case2 ... (2 at a time, 4.75 s) -> prints scores
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing; B=claude-v8/blocksa; cfg=$1; shift; mkdir -p $B/fs
SC(){ ./bin/local_scorer $1 $2 | tail -1 | grep -o '[0-9.]*$'; }
cs=("$@"); line="$cfg:"
for ((i=0;i<${#cs[@]};i+=2)); do for c in "${cs[@]:i:2}"; do s=${c%%_*}; t=${c#*_}; env $cfg BSA_SEC=${SEC:-4.75} $B/bsa benchmarks/$s/$t.in > $B/fs/$c.out 2>$B/fs/$c.err & done; wait
 for c in "${cs[@]:i:2}"; do s=${c%%_*}; t=${c#*_}; line="$line $(SC benchmarks/$s/$t.in $B/fs/$c.out)"; done; done
echo "$line"
