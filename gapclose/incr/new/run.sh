#!/bin/zsh
# Anneal 1.5s (the clu1/t06 settings) then dbrel for the rest of a 4.7s budget.
# v14m has no order-init hook (no CS_INIT / ROUTE init / fopen of a start file).
# gapclose/loop/agent/dbrel does: argv = instance.in init.out, budget DB_LIMIT.
# Compare each final order to a fresh ROUTE_SECONDS=4.7 bin/v14m.
set -u
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
OUT=$ROOT/gapclose/incr/new
SC=$ROOT/bin/local_scorer
CS=$ROOT/claude-v8/cs
DB=$ROOT/gapclose/loop/agent/dbrel
BM=$ROOT/bin/v14m
mkdir -p $OUT
: > $OUT/log.txt

score() {
  $SC "$1" "$2" | awk '/^points:/{print $2; found=1} END{if(!found) exit 1}'
}

run_one() {
  local tag=$1 inst=$2
  echo "=== $tag anneal $(date +%H:%M:%S) ===" | tee -a $OUT/log.txt
  /usr/bin/time -p -o $OUT/${tag}.ann.time \
    env CS_LIMIT=1.5 CS_SEED=18 CS_T0=1 CS_T1=0.01 CS_K=16 CS_WC0=0.7 CS_BAND=0 \
    $CS < $inst > $OUT/${tag}.ann.out 2> $OUT/${tag}.ann.err
  local ann_rc=$?
  echo "ann_rc=$ann_rc" | tee -a $OUT/log.txt
  echo "=== $tag dbrel $(date +%H:%M:%S) ===" | tee -a $OUT/log.txt
  /usr/bin/time -p -o $OUT/${tag}.db.time \
    env DB_LIMIT=3.2 DB_SEED=1 \
    $DB $inst $OUT/${tag}.ann.out > $OUT/${tag}.incr.out 2> $OUT/${tag}.db.err
  local db_rc=$?
  echo "db_rc=$db_rc" | tee -a $OUT/log.txt
  if [[ $db_rc -ne 0 ]]; then
    echo "dbrel failed; scoring anneal order as incr" | tee -a $OUT/log.txt
    cp $OUT/${tag}.ann.out $OUT/${tag}.incr.out
  fi
  echo "=== $tag beam $(date +%H:%M:%S) ===" | tee -a $OUT/log.txt
  /usr/bin/time -p -o $OUT/${tag}.beam.time \
    env ROUTE_SECONDS=4.7 \
    $BM < $inst > $OUT/${tag}.beam.out 2> $OUT/${tag}.beam.err
  local bm_rc=$?
  echo "beam_rc=$bm_rc" | tee -a $OUT/log.txt
  local ian ii ib
  ian=$(score $inst $OUT/${tag}.ann.out)
  ii=$(score $inst $OUT/${tag}.incr.out)
  ib=$(score $inst $OUT/${tag}.beam.out)
  echo "$tag anneal=$ian incr=$ii beam=$ib" | tee -a $OUT/log.txt
}

run_one clu1_t06 $ROOT/benchmarks/clu1/t06.in
run_one sparse5_t10 $ROOT/benchmarks/sparse5/t10.in
run_one mirror7_t01 $ROOT/benchmarks/mirror7/t01.in

python3 - << 'PY'
from pathlib import Path
p = Path("/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/gapclose/incr/new/log.txt")
rows = []
for line in p.read_text().splitlines():
    if " incr=" in line and line.startswith(("clu1", "sparse5", "mirror7")):
        parts = dict(tok.split("=", 1) for tok in line.split()[1:])
        rows.append((line.split()[0], float(parts["anneal"]), float(parts["incr"]), float(parts["beam"])))
si = sum(r[2] for r in rows)
sb = sum(r[3] for r in rows)
verdict = "KEEP" if si > sb else "DROP"
out = []
out.append("hook: v14m has no init file; anneal 1.5s (CS_T0=1 CS_K=16 CS_WC0=0.7 CS_SEED=18) then dbrel DB_LIMIT=3.2")
out.append("compare: fresh bin/v14m ROUTE_SECONDS=4.7")
for tag, a, i, b in rows:
    out.append(f"{tag} anneal={a:.10f} incr={i:.10f} beam={b:.10f} delta={i-b:+.10f}")
out.append(f"sum_incr={si:.10f} sum_beam={sb:.10f} delta={si-sb:+.10f}")
out.append(verdict)
text = "\n".join(out) + "\n"
Path("/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/gapclose/incr/new/results.txt").write_text(text)
print(text, end="")
PY
