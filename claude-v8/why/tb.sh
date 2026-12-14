#!/bin/bash
# tb.sh INST ORDER D0 W [VAR=VAL ...] : run tailbeam, verify with local_scorer, print one line: stats | scorer points
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
S=/private/tmp/claude-501/s/186097679983/scratchpad/why
inst=$1; ord=$2; d0=$3; w=$4; shift 4
out=$S/tb_$$.out
line=$(env "$@" $ROOT/claude-v8/why/tailbeam $inst $ord $d0 $w 2>&1 >$out | tail -1 | sed 's/^tailbeam //')
echo "$* | $line | scorer $($ROOT/bin/local_scorer $inst $out | tail -1 | awk '{print $2}')"
rm -f $out
