#!/bin/bash
# diag.sh "Benv" INST... : per instance, base and B (env) concurrently with ROUTE_APDIAG; prints r0 stats, last-round stats, retention
F=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/apfb; B="$1"; shift
for i in "$@"; do nm=$(basename $i .in)
 ROUTE_CLOCK=2.55 ROUTE_APDIAG=1 $F/bin/fbd < $i 2>$F/out/$nm.a.err >/dev/null &
 env ROUTE_CLOCK=2.55 ROUTE_APDIAG=1 $B $F/bin/fbd < $i 2>$F/out/$nm.b.err >/dev/null; wait
 r0=$(grep 'APFB r0' $F/out/$nm.a.err | sed 's/APFB r0 //'); rl=$(grep 'APFB r[1-9]' $F/out/$nm.b.err | tail -1 | sed 's/APFB //')
 ra=$(grep APRET $F/out/$nm.a.err | awk '{print $3}'); rb=$(grep APRET $F/out/$nm.b.err | awk '{print $5}')
 echo "$nm | $r0 | $rl | ret base $ra fb $rb"; rm -f $F/out/$nm.a.err $F/out/$nm.b.err
done
