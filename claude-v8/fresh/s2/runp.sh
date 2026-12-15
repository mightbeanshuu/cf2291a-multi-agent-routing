#!/bin/bash
# runp.sh BIN "files" "seeds" [extra env]  -> prints mean points per file; runs 4 in parallel
BIN="$1"; FILES=$2; SEEDS=$3
for f in $FILES; do
  for s in $SEEDS; do
    echo "$f $s"
  done
done | xargs -P 4 -n 2 sh -c "$BIN \$0 1.85 \$1 2>&1 >/dev/null | grep points | awk -v f=\$0 -v s=\$1 '{print f, s, \$2}'" | sort | awk '{split($1,a,"/");k=a[length(a)];sum[k]+=$3;cnt[k]++;v[k]=v[k]" "$3} END{for(k in sum)printf "%s mean %.4f n %d :%s\n",k,sum[k]/cnt[k],cnt[k],v[k]}' | sort
