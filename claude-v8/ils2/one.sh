#!/bin/bash
# one.sh BIN TAG WARM TESTPATH
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing; D=$ROOT/claude-v8/ils2
n=$(echo $4 | sed "s#benchmarks/##;s#/#_#;s#.in##")
w=; [ -n "$3" ] && w=$D/base/$n.out
$1 ${TLV:-4.6} ${SEED:-1} $w < $ROOT/$4 > $D/out/$2/$n.out 2> $D/out/$2/$n.err
