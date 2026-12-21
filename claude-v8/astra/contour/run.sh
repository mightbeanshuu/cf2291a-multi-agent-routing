#!/bin/bash
set -eu
tag=$1; offset=$2; reps=$3; shift 3
export SEED0=$offset NJ=3 SECS=1.85
mkdir -p contour/out
printf "%s seeds %s-%s tests %s %s\n" "$tag" "$((offset+1))" "$((offset+reps))" "${TESTS:-all}" "$*" >> contour/jobs.txt
python3 - "$tag" "$reps" ../astra/stack/sub "$@" <<'PY'
s=open('run.py').read().replace("SP='out'","SP='contour/out'").replace("open('runs.csv'","open('contour/runs.csv'")
exec(s)
PY
python3 - "$tag" sub <<'PY'
exec(open('ana.py').read().replace("open('runs.csv'","open('contour/runs.csv'"))
PY
python3 contour/log.py "$tag"
