#!/bin/zsh
D=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fresh
mkdir -p $1
for f in $(cat $D/tests.txt); do echo $f; done | xargs -P 2 -n 1 $D/one.sh $1 "$2"
