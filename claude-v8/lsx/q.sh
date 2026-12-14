#!/bin/bash
# q.sh "ENV..." files... -> mean score over files (seed 1), 2 parallel
SP=/private/tmp/claude-501/s/186097679983/scratchpad/q$$; mkdir -p $SP; ENVS=$1; shift; tot=0; out=""
run(){ f=$1; b=$(basename $f .in); env $ENVS LS_SEC=${SEC:-1.85} ROUTE_SEED=${SEED:-1} ${BIN:-bin/lsx} < $f > $SP/$b.out 2>/dev/null; ../../bin/local_scorer $f $SP/$b.out | tail -1 | grep -o '[0-9.]*$' > $SP/$b.sc; }
set -- "$@"; while [ $# -gt 0 ]; do run $1 & if [ $# -gt 1 ]; then run $2 & shift; fi; wait; shift; done
for f in $SP/*.sc; do v=$(cat $f); out="$out $(printf %.3f $v)"; tot=$(echo "$tot+$v"|bc); done
echo "$ENVS | $tot |$out"; rm -rf $SP
