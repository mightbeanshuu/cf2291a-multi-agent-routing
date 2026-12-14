#!/usr/bin/env python3
"""Exercise both beam directions with independent full-route checks enabled."""
import hashlib
import json
import os
import subprocess
from benchmark import ROOT, generate, write
from official_check import compare

dest = ROOT / 'results' / os.environ.get('VERIFY_TAG', 'v6-revised-checks')
dest.mkdir(exist_ok=True)
exe = ROOT / os.environ.get('VERIFY_CHECK_EXE', 'bin/blockbeam-check')
rows = []
for family in ('random', 'dense'):
    data, _ = generate(32, family, 2026121001)
    path = dest / f'beam-{family}.in'
    write(data, path)
    for length in map(int, os.environ.get('BEAM_TEST_LENGTHS', '2,3').split(',')):
        env = dict(os.environ, ROUTE_SECONDS='1.2', ROUTE_SEED='34901',
                   ROUTE_BEAM_WIDTH='16', ROUTE_BEAM_BLOCK=str(length))
        run = subprocess.run([str(exe)], input=path.read_text(), text=True,
                             capture_output=True, env=env, timeout=5)
        assert run.returncode == 0, run.stderr
        telemetry = json.loads(run.stderr)
        assert telemetry['beam_passes'] >= 2, 'Both beam directions must execute'
        out = dest / f'beam-{family}-{length}.out'
        out.write_text(run.stdout)
        out.with_suffix('.stderr').write_text(run.stderr)
        checked = compare(path, out)
        assert checked['valid']
        rows.append(dict(family=family, block_length=length, **checked, telemetry=telemetry))
result = dict(binary=str(exe.relative_to(ROOT)), binary_sha256=hashlib.sha256(exe.read_bytes()).hexdigest(),
              cases=rows)
(dest / 'beam-directions.json').write_text(json.dumps(result, indent=2) + '\n')
print(json.dumps(dict(valid=len(rows), minimum_passes=min(r['telemetry']['beam_passes'] for r in rows))))
