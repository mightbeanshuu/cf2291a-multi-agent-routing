#!/bin/bash
# sweep.sh "ENVSTR" inst... -> prints envstr and mean points
D=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
ENV="$1"; shift
tot=0; s=""
for t in "$@"; do
  f=$D/benchmarks/mirror9/$t.in; [ -f $f ] || f=$t
  o=$(mktemp); env $ENV INDEP_SECONDS=${SECS:-1.85} $D/claude-v8/indep/${BIN:-indep} < $f > $o 2>/dev/null
  p=$($D/bin/local_scorer $f $o | awk '/points/{print $2}'); rm $o
  s="$s $(printf %.3f $p)"
done
echo "$ENV |$s"
