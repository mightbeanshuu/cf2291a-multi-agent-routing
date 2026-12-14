#!/bin/bash
# mk.sh TAG SEED "ENV..." BIN  -> job lines for dev set
TAG=$1;SEED=$2;ENVS=$3;BIN=$4;SET=${5:-dev.txt}
for f in $(cat /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/ls/$SET); do echo "$TAG $SEED $f env LS_SEC=4.75 $ENVS $BIN"; done
