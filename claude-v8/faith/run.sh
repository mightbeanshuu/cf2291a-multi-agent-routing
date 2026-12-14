#!/bin/zsh
# usage: run.sh BIN INSTANCE [ENV=VAL ...]  -> prints points (and saves order to $OUTDIR or /tmp-scratch)
B=$1; I=$2; shift 2
O=${OUTDIR:-/private/tmp/claude-501/s/186097679983/scratchpad/faith}; mkdir -p $O
f=$O/$(basename $I .in)_$$_$RANDOM.out
env "$@" $B < $I > $f 2>/dev/null
p=$(/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer $I $f | grep points | awk '{print $2}')
echo "$p $f"
