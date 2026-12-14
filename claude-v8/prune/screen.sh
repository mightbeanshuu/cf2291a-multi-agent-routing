#!/bin/bash
# screen.sh OUTFILE W "inst glob" cfg1 cfg2 ...
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/prune
o=$1;w=$2;g=$3;shift 3
for c in "$@"; do for f in inst/$g.in; do echo "$c $(basename $f .in) $w"; done; done | xargs -P 2 -L 1 ./scr1.sh >> $o
