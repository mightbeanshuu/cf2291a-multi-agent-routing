#!/bin/bash
# run5.sh BIN [VAR=VAL ...]  -> raw score per nw9 test, % vs champion, user CPU s. Max 3 parallel.
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
SC=/private/tmp/claude-501/s/186097679983/scratchpad/fbx
bin=$1; shift
tests="${TESTS:-d01 d14 d15 s10 s23}"
ch(){ case $1 in d01) echo 49.159;; d14) echo 46.730;; d15) echo 44.365;; s10) echo 37.680;; s23) echo 36.557;; esac; }
one(){ t=$1; shift; out=$SC/r_${t}_$$.out
  /usr/bin/time -p env "$@" $bin < $ROOT/benchmarks/nw9/$t.in > $out 2>$out.err; tm=$(awk '/^user/{print $2}' $out.err)
  p=$($ROOT/bin/local_scorer $ROOT/benchmarks/nw9/$t.in $out | tail -1 | awk '{printf "%.3f",$2}')
  echo "$t $p $tm" > $SC/res_${t}_$$.txt; rm -f $out $out.err; }
i=0
for t in $tests; do one $t "$@" & i=$((i+1)); if [ $((i%3)) -eq 0 ]; then wait; fi; done; wait
line=""; sd=0; ss=0
for t in $tests; do read tt p tm < $SC/res_${t}_$$.txt; rm -f $SC/res_${t}_$$.txt
  pct=$(awk -v p=$p -v c=$(ch $t) 'BEGIN{printf "%+.2f",100*(p/c-1)}')
  line="$line $t $p ($pct%, ${tm}s)"; done
echo "$(basename $bin) $* |$line"
