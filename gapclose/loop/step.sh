#!/bin/zsh
# One non-beam refinement. Usage: step.sh TICK
set -e
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
TICK=${1:?tick}
CS=$ROOT/claude-v8/cs
SC=$ROOT/bin/local_scorer
OUT=$ROOT/gapclose/loop
mkdir -p $OUT/runs
T0s=(0.25 0.5 1 2 4)
Ks=(4 8 12 16 24)
WCs=(0.7 1.0 1.6 2.5)
i=$((TICK - 1))
T0=$T0s[$((i % 5 + 1))]
K=$Ks[$(((i / 5) % 5 + 1))]
WC=$WCs[$(((i / 25) % 4 + 1))]
run() {
  local name=$1 inst=$2
  CS_LIMIT=6 CS_SEED=$TICK CS_T0=$T0 CS_T1=0.01 CS_K=$K CS_WC0=$WC CS_BAND=0 \
    $CS < $inst > $OUT/runs/${name}_$TICK.out 2> $OUT/runs/${name}_$TICK.err
  local pts
  pts=$($SC $inst $OUT/runs/${name}_$TICK.out | awk '/^points:/{print $2}')
  echo $pts
}
run t06 $ROOT/benchmarks/clu1/t06.in > $OUT/runs/t06_$TICK.pts &
run t10 $ROOT/benchmarks/sparse5/t10.in > $OUT/runs/t10_$TICK.pts &
wait
p06=$(cat $OUT/runs/t06_$TICK.pts)
p10=$(cat $OUT/runs/t10_$TICK.pts)
echo "tick=$TICK T0=$T0 K=$K WC=$WC t06=$p06 t10=$p10" | tee -a $OUT/log.txt
python3 - << PY
import os
p="$ROOT/gapclose/loop/best.txt"
tick=$TICK
t06=float("$p06" or 0)
t10=float("$p10" or 0)
b06=b10=-1.0
bt=0
if os.path.exists(p):
    d={}
    for line in open(p):
        if "=" in line:
            k,v=line.split("=",1)
            d[k.strip()]=v.strip()
    b06=float(d.get("t06",-1))
    b10=float(d.get("t10",-1))
    bt=int(float(d.get("tick",0)))
if t06>b06: b06,bt=t06,tick
if t10>b10: b10,bt=t10,tick
open(p,"w").write(f"tick={bt}\\nt06={b06}\\nt10={b10}\\nlast={tick}\\n")
print(f"best t06={b06} t10={b10}")
PY
