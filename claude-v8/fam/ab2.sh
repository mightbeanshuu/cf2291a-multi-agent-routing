#!/bin/bash
# ab.sh TAG "BINA ENV.." "BINB ENV.." "SEEDS" inst... : runs A and B concurrently (2 procs) per (instance,seed); appends "inst seed a b ta tb" to res/TAG.txt
F=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fam; P=$F/../..
TAG=$1; A=($2); B=($3); SEEDS=$4; shift 4; mkdir -p $F/res $F/out/$TAG
for f in "$@"; do for s in $SEEDS; do t=$(basename $f .in)
 oa=$F/out/$TAG/$t-$s-a.out; ob=$F/out/$TAG/$t-$s-b.out
 ( /usr/bin/time -p env ROUTE_SECONDS=${SECS:-4.75} ROUTE_SEED=$s ${A[@]:1} sh -c "$F/bin/${A[0]} < $f > $oa 2>/dev/null" 2> $oa.t ) &
 ( /usr/bin/time -p env ROUTE_SECONDS=${SECS:-4.75} ROUTE_SEED=$s ${B[@]:1} sh -c "$F/bin/${B[0]} < $f > $ob 2>/dev/null" 2> $ob.t ) &
 wait
 a=$($P/bin/local_scorer $f $oa | tail -1 | grep -o '[0-9.]*$'); b=$($P/bin/local_scorer $f $ob | tail -1 | grep -o '[0-9.]*$')
 ta=$(awk '/user/{print $2}' $oa.t); tb=$(awk '/user/{print $2}' $ob.t)
 echo "$t $s $a $b $ta $tb" >> $F/res/$TAG.txt
done; done
