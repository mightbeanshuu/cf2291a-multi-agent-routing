from pathlib import Path
from datetime import datetime,timezone
import hashlib,json

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
experiments=[]
for folder in ['c918-smooth-clock-scaled','c919-retro','c919-retro-swap','c919-retro-check',
               'c919-retro-gated-full','c919-reach','c919-reach-holdout','c919-reach-full','c919-reach-full-holdout']:
    path=ROOT/'results'/folder/'report.json'
    rows=json.loads(path.read_text())
    assert all(row['valid'] for row in rows),folder
    item=dict(report=str(path.relative_to(ROOT)),runs=len(rows),valid=len(rows),
              report_sha256=hashlib.sha256(path.read_bytes()).hexdigest())
    summary=path.with_name('summary.json')
    if summary.exists():item['summary']=json.loads(summary.read_text())
    experiments.append(item)

retro=json.loads((ROOT/'results/c919-retro-gated-full/summary.json').read_text())
ordinary=0.0
for case,p in retro['pairs'].items():
    if case.split('/')[-1] not in ['t10','t23']:
        ordinary+=p['retro-gated-scaled']-p['baseline-scaled']

manifest=dict(
    saved_utc=datetime.now(timezone.utc).isoformat(),target=910,achieved=False,
    best_recorded_official=dict(score=907.859,release='releases/v14Lb/submission.cpp',submission_id=401839077),
    official_submission_made=False,release_promoted=False,clipboard_changed=False,
    baseline='Expanded v14SC research snapshot inherited from experiments/codex-918/current-baseline.cpp; solver.cpp and releases were not modified.',
    calibration=dict(solver_deadline=4.75,cpu_clock_multiplier=2.59,
        note='Clock-scaled binaries only emulate relative compute; local points are not official contest scores.'),
    experiments=experiments,total_solver_runs=sum(e['runs'] for e in experiments),
    total_valid=sum(e['valid'] for e in experiments),
    exact_pair_cost_oracle=json.loads((ROOT/'results/c919-pair-cost-check.json').read_text()),
    decisions=[
        dict(method='Backup-link estimate',decision='Not promoted',reason='Resumed faithful clock-scaled test: -0.138405 over ten pairs; previous fixed-width result only +0.055369.'),
        dict(method='Retroactive insertion into the last 2/4/8 prefix positions',decision='Rejected',reason='All three variants lost 0.266 to 0.405 aggregate pilot points and required extra runtime.'),
        dict(method='Repair recent agents while preserving the new endpoint',decision='Not promoted',
             reason='All pilot settings lost overall. Gated full solver gained +0.138899, but +0.124656 came from sparse controls where repair was disabled.',
             ordinary_family_gain=ordinary),
        dict(method='Cost-based lookahead neighborhood with exact minimum adjacency regret',decision='Not promoted',
             reason='Initial full solver +0.631911 (6 wins, 2 ties, 2 losses), separate full solver -0.446696 (1 win, 9 losses). Fixed-width 1.2 coefficient gained +0.375711 and +0.210337, but the gain did not survive the full pipeline reliably.')
    ],
    implementation=dict(
        retro='build_retro.py creates a beam that stores the recent nine nodes and reconstructs insertion/swap decisions through parent histories. Exact cost/window/precedence audits are enabled by RETRO_AUDIT.',
        reach='build_reach.py replaces the fixed Smith-rank band with all admissible links, ranked by exact unconstrained adjacency regret computed by binary search over prefix sums.',
        regeneration=['python3 experiments/codex-919/build_retro.py','python3 experiments/codex-919/build_full.py','python3 experiments/codex-919/build_reach.py'],
        resume='Do not promote the positive training result alone. New variants need independent full-pipeline validation with clock scaling.'),
    source_hashes={p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in sorted(HERE.iterdir()) if p.suffix in ['.cpp','.h','.py']},
)
(HERE/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
print(json.dumps(dict(runs=manifest['total_solver_runs'],valid=manifest['total_valid'],ordinary_retro_gain=ordinary,achieved=False)))
