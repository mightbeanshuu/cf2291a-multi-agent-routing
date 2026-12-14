#!/bin/zsh
# usage: score.sh outdir  -> name points cost/B
D=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
for f in $(cat $D/claude-v8/fresh/tests.txt); do b=$(basename $(dirname $f))_$(basename $f .in);
  r=$($D/bin/local_scorer $D/$f $1/$b.out 2>/dev/null); p=$(echo "$r" | grep points | awk '{print $2}'); c=$(echo "$r" | grep cost | awk '{split($0,a," "); print a[2]/a[4]}')
  echo "$b $p $c $(echo "$r" | grep -c 'valid: yes')"; done
