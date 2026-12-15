import argparse
import json
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(ROOT))
from official_check import compare

ap = argparse.ArgumentParser()
ap.add_argument('--tag', default='temporal-pilot')
ap.add_argument('--width', type=int, default=1000)
ap.add_argument('--modes', type=int, nargs='+', default=[0, 1, 2])
ap.add_argument('--cases', nargs='+', default=['f01', 'f02', 'f04', 'f11', 'f14', 'f25'])
ap.add_argument('--period', type=int, default=8)
ap.add_argument('--seconds', type=float, default=0)
ap.add_argument('--binary', default='beam_probe')
ap.add_argument('--holdout', action='store_true')
args = ap.parse_args()
dest = HERE / args.tag
dest.mkdir(exist_ok=True)
rows = []
for ci, case in enumerate(args.cases):
    inp = ROOT / f'claude-v8/basin/inst/{case}.in'
    ref = ROOT / f'claude-v8/basin/champ/{case}_1.85.out'
    if args.holdout:
        inp, ref = HERE / f'holdout/{case}.in', HERE / f'holdout/{case}.out'
    for mode in args.modes if ci % 2 == 0 else args.modes[::-1]:
        stem = dest / f'{case}-m{mode}'
        command = [str(HERE / args.binary), str(inp), str(ref), str(args.width), str(mode), str(args.period), str(args.seconds)]
        start = time.monotonic()
        p = subprocess.run(command, capture_output=True, timeout=180)
        stem.with_suffix('.out').write_bytes(p.stdout)
        stem.with_suffix('.stderr').write_bytes(p.stderr)
        assert p.returncode == 0, (case, mode, p.stderr)
        check = compare(inp, stem.with_suffix('.out'))
        assert check['valid'], check
        telemetry = json.loads(p.stderr.decode().strip().splitlines()[-1])
        row = dict(case=case, width=args.width, period=args.period, seconds=args.seconds,
                   wall=time.monotonic()-start, **telemetry, **check)
        rows.append(row)
        (dest / 'report.json').write_text(json.dumps(rows, indent=2))
        print(json.dumps(row), flush=True)
summary = {}
for mode in args.modes:
    subset = [r for r in rows if r['mode'] == mode]
    summary[mode] = dict(score=sum(r['official_score'] for r in subset), cpu=sum(r['cpu'] for r in subset))
(dest / 'summary.json').write_text(json.dumps(summary, indent=2))
print(json.dumps(summary), flush=True)
