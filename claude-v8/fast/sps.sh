#!/bin/bash
# sps.sh BINA BINB TEST... : real-mode states per second at ROUTE_CLOCK=2.55 (FBDIAG builds), the two binaries side by side per test and seed.
# Prints per test: sum over rounds of Wavg*sec ("state-seconds") per binary and mean sps of round 0.
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
B=$ROOT/claude-v8/fast/bin; T=/private/tmp/claude-501/s/186097679983/scratchpad/sps; mkdir -p $T
a=$1; b=$2; shift 2; cd $ROOT
for t in "$@"; do for s in 1 2; do
  ROUTE_SEED=$s ROUTE_CLOCK=2.55 $B/$a < benchmarks/$t.in 2> $T/a.err >/dev/null &
  ROUTE_SEED=$s ROUTE_CLOCK=2.55 $B/$b < benchmarks/$t.in 2> $T/b.err >/dev/null &
  wait
  echo "$t s$s | $a $(grep '^rd ' $T/a.err | awk '{w+=$4*1; n++; s+=$8; if($2==0)r0=$8} END{printf "rounds %d Wavg_mean %.0f sps_r0 %.0f sps_mean %.0f",n,w/n,r0,s/n}') | $b $(grep '^rd ' $T/b.err | awk '{w+=$4*1; n++; s+=$8; if($2==0)r0=$8} END{printf "rounds %d Wavg_mean %.0f sps_r0 %.0f sps_mean %.0f",n,w/n,r0,s/n}')"
  rm -f $T/*.err
done; done
