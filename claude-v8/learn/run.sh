#!/bin/bash
# run.sh LIST : dump+label every instance path in LIST (2 at a time) -> out/<tag>.txt
cd "$(dirname "$0")"
one(){ f=$1; t=$(basename $(dirname $(dirname $f)))_$(basename $f .in); [ -s out/$t.txt ] && grep -q "^ST .* P" out/$t.txt && [ -f out/$t.done ] && return
 LN_OUT=out/$t.txt LN_K=24 LN_D=1,2,4 LN_WC=500,1500 ./bin/dump2000 < $f 2>/dev/null >/dev/null; touch out/$t.done; }
export -f one
cat $1 | xargs -P 2 -I{} bash -c 'one {}'
