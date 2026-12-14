#!/bin/zsh
# one.sh outdir envstring file
D=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
f=$3; b=$(basename $(dirname $f))_$(basename $f .in)
env ${=2} $D/claude-v8/fresh/${BIN:-fresh} < $D/$f > $1/$b.out
