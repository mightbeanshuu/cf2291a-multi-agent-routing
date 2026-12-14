#!/usr/bin/env python3
"""Exercise the score-bound bypass for zero and very small quality totals."""
import json
import os
import subprocess
from benchmark import ROOT, generate, write
from official_check import compare

dest = ROOT / 'results' / os.environ.get('VERIFY_TAG', 'v7-release-checks')
dest.mkdir(exist_ok=True)
rows = []
for tiny in (False, True):
    d, _ = generate(32, 'random', 20261210301)
    d['L'], d['B'] = 1, 32
    d['agents'] = [(0, 0, 1, 1)] * 32
    d['S'] = [[((u * 19 + v * 7) % 6) / 1000 if tiny and u != v else 0
               for v in range(32)] for u in range(32)]
    name = 'tiny-quality' if tiny else 'zero-quality'
    path, out = dest / f'{name}.in', dest / f'{name}.out'
    write(d, path)
    run = subprocess.run([str(ROOT / os.environ.get('VERIFY_CHECK_EXE', 'bin/v7-check'))], input=path.read_text(),
                         text=True, capture_output=True, timeout=5,
                         env=dict(os.environ, ROUTE_SECONDS='1.2', ROUTE_BEAM_WIDTH='16'))
    assert run.returncode == 0, run.stderr
    out.write_text(run.stdout)
    out.with_suffix('.stderr').write_text(run.stderr)
    meta = json.loads(run.stderr)
    checked = compare(path, out)
    assert checked['valid'] and meta['beam_passes'] >= 2
    assert (checked['official_score'] > 0) == tiny
    rows.append(dict(case=name, **checked, telemetry=meta))
(dest / 'quality-extremes.json').write_text(json.dumps(rows, indent=2) + '\n')
print('Zero/tiny-quality score-bound bypass: 2 valid cases')
