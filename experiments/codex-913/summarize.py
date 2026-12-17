import hashlib
import json
from pathlib import Path
from datetime import datetime

HERE=Path(__file__).resolve().parent
tags=['temporal-pilot','temporal-wide','temporal-holdout','endpoint-pilot',
      'corridor-pilot','corridor-wide','corridor-sparse','corridor-noise2','corridor-escape',
      'delayed-pilot','delayed-holdout','continuation-pilot','continuation-holdout',
      'continuation-sparse','continuation-fixed-holdout','continuation-fixed-sparse',
      'sink-fixed-holdout','sink-fixed-sparse']
experiments={}
for tag in tags:
    path=HERE/tag/'report.json'
    if not path.exists():
        continue
    rows=json.loads(path.read_text())
    record=dict(runs=len(rows),all_valid=all(r['valid'] for r in rows),report=str(path.relative_to(HERE)))
    record['superseded_ranking_runs']=sum(r.get('implementation')=='sink-group-v0' for r in rows)
    if tag=='endpoint-pilot':
        record['superseded_ranking_runs']=sum(bool(r['mode']&8) for r in rows)
    if rows and 'ratio' in rows[0]:
        groups={}
        for ratio, phase in sorted({(r['ratio'],r['phase']) for r in rows}):
            group=[r for r in rows if (r['ratio'],r['phase'])==(ratio,phase)]
            groups[f'ratio{ratio}_phase{phase}']=dict(runs=len(group),score_sum=sum(r['official_score'] for r in group),cpu_sum=sum(r['cpu'] for r in group))
        record['by_schedule']=groups
    elif rows and 'mode' in rows[0]:
        by_mode={}
        key='continuation_mode' if 'continuation_mode' in rows[0] else 'mode'
        for mode in sorted({r[key] for r in rows}):
            group=[r for r in rows if r[key]==mode]
            by_mode[str(mode)]=dict(runs=len(group),score_sum=sum(r['official_score'] for r in group),cpu_sum=sum(r['cpu'] for r in group))
        record['by_mode']=by_mode
    elif rows:
        record['max_offline_gain_pct']=max(r['gain_pct'] for r in rows)
        record['cpu_range']=[min(r['cpu'] for r in rows),max(r['cpu'] for r in rows)]
    experiments[tag]=record
audit=json.loads((HERE/'corridor-check/report.json').read_text())
delayed_audit=json.loads((HERE/'delayed-check/report.json').read_text())
continuation_audit=json.loads((HERE/'continuation-check/report.json').read_text())
continuation_control=json.loads((HERE/'continuation-check/control.json').read_text())
hashes={}
for path in sorted(HERE.iterdir()):
    if path.is_file() and path.suffix in {'.py','.cpp','.h','.md'}:
        hashes[path.name]=hashlib.sha256(path.read_bytes()).hexdigest()
checkpoint=dict(updated_at=datetime.now().astimezone().isoformat(),target_official_score=913,
    target_verified=False,release_promoted=False,official_submissions_made=0,
    status='No tested method establishes a 913+ candidate. See README.md for measured results and limits.',
    optimization_runs=sum(r['runs'] for r in experiments.values()),
    all_optimization_outputs_valid=all(r['all_valid'] for r in experiments.values()),
    sanitizer_audit_runs=len(audit),all_audit_outputs_valid=all(r['valid'] for r in audit),
    delayed_audit=delayed_audit,
    continuation_sanitizer_runs=len(continuation_audit),
    all_continuation_audit_outputs_valid=all(r['valid'] for r in continuation_audit),
    continuation_control=continuation_control,
    experiments=experiments,sha256=hashes)
(HERE/'checkpoint.json').write_text(json.dumps(checkpoint,indent=2)+'\n')
print(json.dumps({k:v for k,v in checkpoint.items() if k not in {'sha256','experiments'}},indent=2))
