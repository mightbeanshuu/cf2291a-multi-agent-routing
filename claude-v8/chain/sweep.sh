#!/bin/zsh
# sweep.sh INST SECONDS cfg1 cfg2 ... : runs chain with each cfg, 2 at a time, prints points
I=$1; T=$2; shift 2; O=/private/tmp/claude-501/s/186097679983/scratchpad/chain; D=${0:a:h}
run1(){ local cfg="$1"; local f=$O/sw_$(echo "$1$T$I"|md5 -q).out; local d=$(env ${=cfg} ROUTE_SECONDS=$T $D/${BIN:-chain} < $I 2>&1 >$f); local p=$($D/../../bin/local_scorer $I $f | grep points); echo "$cfg | $p | $d"; rm -f $f; }
while (( $# > 0 )); do
  run1 "$1" & ; if (( $# > 1 )); then run1 "$2" & ; fi; wait; shift; (( $# > 0 )) && shift
done
