#!/bin/bash
# dbg.sh BIN INST TS [K=V...] : one diagnostic run, prints stderr + points
D=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing; F=$D/claude-v8/retune; B=$1; I=$2; T=$3; shift 3
o=$F/out/dbg_$$_$(basename $I .in).out
env ROUTE_DBG=1 ROUTE_TS=$T "$@" $F/bin/$B < $I > $o 2> $o.e; echo "$(basename $I) $(tr '\n' ' ' < $o.e) $($D/bin/local_scorer $I $o | grep -o 'points: [0-9.]*')"; rm -f $o $o.e
