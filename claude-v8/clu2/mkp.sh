#!/bin/bash
# mkp.sh "SEEDS" SETFILE TAGA "CMDA" TAGB "CMDB" -> interleaved job lines (A,B adjacent -> run concurrently)
SEEDS=$1;SET=$2
for s in $SEEDS; do for f in $(cat $SET); do echo "$3 $s $f $4"; echo "$5 $s $f $6"; done; done
