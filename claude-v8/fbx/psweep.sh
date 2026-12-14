#!/bin/bash
# psweep.sh SET CFGFILE "SEEDS" -> CFGFILE lines: name -Dflags... ; appends to claude-v8/fbx/res_SET.txt
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
SET=$1; CF=$2; SEEDS=${3:-"1 2"}
while read -r line; do [ -z "$line" ] && continue; set -- $line; n=$1; shift; for s in $SEEDS; do claude-v8/fbx/tune.sh $SET $s $n "$@" </dev/null | tee -a claude-v8/fbx/res_$SET.txt; done; done < $CF
