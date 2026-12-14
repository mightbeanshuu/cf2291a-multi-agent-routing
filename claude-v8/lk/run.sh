#!/bin/bash
# run.sh NAME "ENV=.." "insts" [SEED] [BIN]  -> appends to lk/LOG.md
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
name=$1; envs=$2; insts=${3:-"t01a t15a s10a s23a c06a t17a"}; seed=${4:-1}; bin=${5:-claude-v8/lk/lk}
mkdir -p claude-v8/lk/out/$name
for f in $insts; do echo $f; done | xargs -P 3 -I{} claude-v8/lk/one.sh $name {} $seed $bin $envs
python3 claude-v8/lk/summ.py "$name" "$insts" "$seed" "$envs"
