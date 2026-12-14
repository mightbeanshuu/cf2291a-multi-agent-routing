#!/bin/bash
# mkjobs.sh SET(tune|hold) TAG BIN [ENV...] : paired jobs v14a1 vs BIN on the set
SET=$1; TAG=$2; BIN=$3; shift 3
I=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/win/inst
if [ $SET = tune ]; then idx="1 2"; seeds="1 2"; else idx="3 4"; seeds="3 4"; fi
for i in $idx; do for r in w03 w09 w22 w16 w17 w04; do for s in $seeds; do
 echo "v14a1 4.75 $s $I/${r}_$i.in $TAG"; echo "$BIN 4.75 $s $I/${r}_$i.in $TAG $*"; done; done; done
