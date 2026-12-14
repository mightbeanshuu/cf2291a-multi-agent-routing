#!/bin/bash
# sweep.sh SET CFGFILE SEEDS -> CFGFILE lines: name -Dflags...
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
SET=$1; CF=$2; SEEDS=${3:-"1 2"}
while read -r line; do [ -z "$line" ] && continue; set -- $line; n=$1; shift; for s in $SEEDS; do claude-v8/sp11/tune.sh $SET $s $n "$@" </dev/null; done; done < $CF
