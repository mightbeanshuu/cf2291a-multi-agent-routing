#!/bin/bash
# tm.sh NAME [W] : phase timers for NAME_h.cpp on t15 t10 t13
N=$1; W=${2:-3000}
python3 tim.py ${N}_h.cpp ${N}_t.cpp && python3 - ${N}_t.cpp <<'PY'
import sys
f=sys.argv[1];s=open(f).read()
s=s.replace('int hl=8;','TMK(5)int hl=8;',1).replace('nxt.clear();if(fbSelA)','TMK(6)nxt.clear();if(fbSelA)',1)
s=s.replace('PH auc %.3f full %.3f gen %.3f sel %.3f build %.3f\\n"','PH auc %.3f full %.3f gen %.3f sel %.3f build %.3f filt %.3f dedup %.3f\\n"').replace('gTm[4]*1e-9*125/3);','gTm[4]*1e-9*125/3,gTm[5]*1e-9*125/3,gTm[6]*1e-9*125/3);')
open(f,'w').write(s)
PY
clang++ -O2 -std=c++17 -DFIXW=$W ${N}_t.cpp -o ${N}_tm && for f in t15 t10 t13; do echo "$f $(./${N}_tm < ../../benchmarks/mirror9/$f.in 2>&1 >/dev/null | grep PH)"; done
