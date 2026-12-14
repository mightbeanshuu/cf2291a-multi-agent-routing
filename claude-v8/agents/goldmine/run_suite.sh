#!/bin/bash
# run_suite.sh BIN SEED [SUITE_DIR]
#   Runs solver BIN (reads stdin, writes stdout; ROUTE_SEED=SEED) on every benchmarks/mirror2/t*.in,
#   scores with bin/local_scorer, prints per-instance points, per-official-test mean, and the total
#   (sum over tests #1..#25 of the per-test mean, comparable to the official 25-test total).
#   At most 2 solver processes run in parallel (JOBS=1 or 2; default 2). Extra env (ROUTE_SECONDS...) is passed through.
set -u
BIN=$(cd "$(dirname "$1")" && pwd)/$(basename "$1"); SEED=${2:-1}
ROOT=$(cd "$(dirname "$0")/../../.." && pwd)
SUITE=${3:-$ROOT/benchmarks/mirror2}
JOBS=${JOBS:-2}; [ "$JOBS" -gt 2 ] && JOBS=2
OUT=$(mktemp -d "${TMPDIR:-/tmp}/mirror2.XXXXXX")
ls "$SUITE"/t*.in | xargs -P "$JOBS" -I{} sh -c 'f="$1"; b=$(basename "$f" .in); ROUTE_SEED='"$SEED"' "'"$BIN"'" < "$f" > "'"$OUT"'/$b.out" 2>/dev/null' _ {}
for f in "$SUITE"/t*.in; do
  b=$(basename "$f" .in)
  v=$("$ROOT/bin/local_scorer" "$f" "$OUT/$b.out" 2>/dev/null | tail -1 | grep -o '[0-9.eE+-]*$')
  echo "$b ${v:-0}"
done | awk '{ printf "%-6s %10.4f\n", $1, $2; t=substr($1,2,2)+0; s[t]+=$2; c[t]++ }
  END { tot=0; printf "---- per official test (mean over variants)\n";
        for (t=1;t<=25;t++) if (c[t]) { printf "#%-3d %10.4f\n", t, s[t]/c[t]; tot+=s[t]/c[t] }
        printf "TOTAL %10.3f\n", tot }'
rm -rf "$OUT"
