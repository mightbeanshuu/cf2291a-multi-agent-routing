#!/bin/bash
# mk.sh TAG "SEEDS" SETFILE CMD... -> job lines to stdout
TAG=$1;SEEDS=$2;SET=$3;shift 3
for s in $SEEDS; do for f in $(cat $SET); do echo "$TAG $s $f $@"; done; done
