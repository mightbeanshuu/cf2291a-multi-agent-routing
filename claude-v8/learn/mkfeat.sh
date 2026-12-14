#!/bin/bash
# mkfeat.sh : feat.py for every finished dump (out/TAG.done) without npz
cd "$(dirname "$0")"; R=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
for d in out/*.done; do t=$(basename $d .done); o=npz/${t/benchmarks/mirror7}.npz; [ -f $o ] && continue
 dir=${t%%_*}; f=${t#*_}
 case $dir in benchmarks) p=$R/benchmarks/mirror7/$f.in;; *) p=$R/claude-v8/$dir/inst/$f.in;; esac
 grep -q "^ST" out/$t.txt && python3 feat.py out/$t.txt $p $o
done
