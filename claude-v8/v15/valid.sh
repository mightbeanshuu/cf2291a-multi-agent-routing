#!/bin/zsh
# valid.sh BIN [SECS] : run BIN once (ROUTE_SECONDS=SECS, default 1.85) on every local copy family and check every output with
# bin/local_scorer; prints one line per copy and a final count. 4 jobs in parallel.
B=${1:A}; S=${2:-1.85}
R=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
O=/private/tmp/claude-501/s/849706899537/scratchpad/v15/valid; mkdir -p $O
L=($R/claude-v8/allf/*.in $R/claude-v8/faith/copies/*.in $R/claude-v8/faith/cl/f6_*.in $R/claude-v8/faith/cl/f19_*.in
   $R/claude-v8/gap2/inst/*.in $R/benchmarks/lp16/*.in $R/benchmarks/ms7e/*.in $R/claude-v8/sp2/gs*.in
   $R/benchmarks/mirror9/t07.in $R/benchmarks/mirror9/t16.in $R/benchmarks/mirror9/t20.in $R/benchmarks/mirror9/t24.in $R/benchmarks/mirror9/t13.in)
one(){ local f=$1; local tag=$(echo $f | sed "s|$R/||;s|/|_|g")
  /usr/bin/time -l env ROUTE_SECONDS=$S $B < $f > $O/$tag.out 2> $O/$tag.err
  local v=$($R/bin/local_scorer $f $O/$tag.out 2>&1 | tr '\n' ' ')
  echo "$tag $(awk '/maximum resident/{printf "%.0fMB",$1/1048576}' $O/$tag.err) $(awk '/ real /{print $1"s"}' $O/$tag.err) $v" }
i=0; for f in $L; do one $f & i=$((i+1)); if (( i % 4 == 0 )); then wait; fi; done; wait
