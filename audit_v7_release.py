#!/usr/bin/env python3
"""Recheck the packaged v7 source, saved holdout outputs, and budget feasibility."""
import hashlib
import json
import os
from pathlib import Path
import subprocess
import time

from official_check import compare

ROOT = Path(__file__).resolve().parent
DEST = ROOT / 'results/v7-resume-audit'
DEST.mkdir(exist_ok=True)
source = ROOT / 'releases/v7/submission.cpp'
binary = ROOT / 'bin/v7-release-audit'
sha = lambda path: hashlib.sha256(path.read_bytes()).hexdigest()
manifest = json.loads((ROOT / 'results/v7-final-holdout/manifest.json').read_text())
assert sha(source) == manifest['configs'][1]['source_sha256']
saved = json.loads((ROOT / 'results/v7-final-holdout/report.json').read_text())
for row in saved:
    path = ROOT / row['case']
    stem = '-'.join(path.relative_to(ROOT).with_suffix('').parts[1:])
    output = ROOT / 'results/v7-final-holdout' / f"{stem}-{row['seed']}-{row['config']}.out"
    result = compare(path, output)
    assert result['valid'] and abs(result['official_score'] - row['official_score']) < 1e-8

cases = [ROOT / 'sample-1.in', ROOT / 'sample-2.in']
cases += sorted((ROOT / 'benchmarks/exact-cost').glob('*.in'))
cases += sorted((ROOT / 'benchmarks').glob('080-budget-stress-*.in'))
rows = []
for path in cases:
    before = time.perf_counter()
    run = subprocess.run([str(binary)], input=path.read_text(), text=True,
                         capture_output=True, timeout=6,
                         env=dict(os.environ, ROUTE_SECONDS='4.45', ROUTE_SEED='20261210'))
    wall = time.perf_counter() - before
    assert run.returncode == 0, run.stderr
    output = DEST / (path.stem + '.out')
    output.write_text(run.stdout)
    output.with_suffix('.stderr').write_text(run.stderr)
    result = compare(path, output)
    assert result['valid'], (path, result)
    telemetry = json.loads(run.stderr)
    if 'exact-budget' in path.name:
        assert telemetry['cost'] == telemetry['budget']
    rows.append(dict(case=str(path.relative_to(ROOT)), wall=wall,
                     telemetry=telemetry, **result))
    print(path.name, result['valid'], round(wall, 3), flush=True)

report = dict(source_sha256=sha(source), binary_sha256=sha(binary),
              saved_holdout_outputs_rechecked=len(saved), cases=rows,
              compile_commands=[
                  'clang++ -std=c++23 -O3 -Wall -Wextra -pedantic releases/v7/submission.cpp -o bin/v7-release-audit',
                  'clang++ -std=c++23 -O1 -g -DLOCAL_CHECK -fsanitize=address,undefined -fno-omit-frame-pointer releases/v7/submission.cpp -o bin/v7-release-audit-check'])
(DEST / 'release-audit.json').write_text(json.dumps(report, indent=2) + '\n')
print(json.dumps(dict(valid=len(rows), saved_outputs_rechecked=len(saved),
                      max_wall=max(r['wall'] for r in rows))), flush=True)
