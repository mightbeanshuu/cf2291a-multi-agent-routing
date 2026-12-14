#!/bin/bash
# valid.sh SRC : compile, check size/first line, ROUTE_SECONDS=1 on all benchmarks/*.in (valid + points), CPU on big cases at default limit
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
SRC=$1;BIN=/private/tmp/claude-501/s/186097679983/scratchpad/vbin_$$;D=/private/tmp/claude-501/s/186097679983/scratchpad/vd_$$;mkdir -p $D
g++ -O2 -std=c++17 -o $BIN $SRC 2>&1 | grep -E 'error|warning: unused' | head -3
echo "bytes $(wc -c < $SRC) | $(head -1 $SRC | cut -c1-120)"
bad=0;tot=0
for f in benchmarks/*.in; do b=$(basename $f .in); ROUTE_SECONDS=1 $BIN < $f > $D/$b.out 2>/dev/null; r=$(./bin/local_scorer $f $D/$b.out 2>&1 | tail -1); tot=$((tot+1)); echo "$r" | grep -q 'points: [0-9]' || { bad=$((bad+1)); echo "BAD $b: $r"; }; done
echo "ROUTE_SECONDS=1: $tot cases, $bad bad"
for f in benchmarks/500-dense.in benchmarks/500-windows.in claude-v8/bat2/../../benchmarks/sparse5/t30.in benchmarks/clu1/t06.in benchmarks/mirror7/t06.in; do /usr/bin/time -p $BIN < $f > $D/x.out 2> $D/x.err; echo "$(basename $f) user+sys $(awk '/^user|^sys/{s+=$2}END{print s}' $D/x.err) $(./bin/local_scorer $f $D/x.out | tail -1)"; done
rm -rf $D $BIN
