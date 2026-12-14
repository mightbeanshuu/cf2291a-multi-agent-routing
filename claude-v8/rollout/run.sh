#!/bin/bash
# run.sh TAG SET SEED BIN [ENV...] -> res/TAG_SET_SEED.txt lines: case score diag ; runs 2 at a time
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/rollout
TAG=$1;SET=$2;SEED=$3;BIN=$4;shift 4;O=res/${TAG}_${SET}_${SEED}.txt;D=/private/tmp/claude-501/s/186097679983/scratchpad/ro_${TAG}_${SET}_${SEED}_$$;mkdir -p $D;: > $O
one(){ f=$1;shift;b=$(basename $f .in); env "$@" ROUTE_SEED=$SEED ROUTE_PFDIAG=1 ./$BIN < $f > $D/$b.out 2> $D/$b.err; v=$(../../bin/local_scorer $f $D/$b.out | tail -1 | grep -o '[0-9.]*$'); echo "$b $v $(grep -v '^{' $D/$b.err | tr '\n' '|')"; }
export -f one 2>/dev/null
fs=(sets/$SET/*.in);i=0
while [ $i -lt ${#fs[@]} ]; do
  f1=${fs[$i]};f2=${fs[$((i+1))]}
  (one $f1 "$@" >> $D/a.txt) & 
  if [ -n "$f2" ]; then (one $f2 "$@" >> $D/b.txt) & fi
  wait; i=$((i+2))
done
cat $D/a.txt $D/b.txt 2>/dev/null | sort > $O; rm -rf $D
awk '{s+=$2}END{printf "%s SUM %.4f n=%d\n",FILENAME,s,NR}' $O
