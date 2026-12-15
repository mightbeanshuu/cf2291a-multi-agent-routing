import hashlib
import json
from pathlib import Path
from datetime import datetime

HERE=Path(__file__).resolve().parent
tags=['temporal-pilot','temporal-wide','temporal-holdout','endpoint-pilot',
      'corridor-pilot','corridor-wide','corridor-sparse','corridor-noise2','corridor-escape']
experiments={}
for tag in tags:
    path=HERE/tag/'report.json'
    if not path.exists():
        continue
    rows=json.loads(path.read_text())
    record=dict(runs=len(rows),all_valid=all(r['valid'] for r in rows),report=str(path.relative_to(HERE)))
    if rows and 'mode' in rows[0]:
        by_mode={}
        for mode in sorted({r['mode'] for r in rows}):
            group=[r for r in rows if r['mode']==mode]
            by_mode[str(mode)]=dict(runs=len(group),score_sum=sum(r['official_score'] for r in group),cpu_sum=sum(r['cpu'] for r in group))
        record['by_mode']=by_mode
    elif rows:
        record['max_offline_gain_pct']=max(r['gain_pct'] for r in rows)
        record['cpu_range']=[min(r['cpu'] for r in rows),max(r['cpu'] for r in rows)]
    experiments[tag]=record
audit=json.loads((HERE/'corridor-check/report.json').read_text())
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
    experiments=experiments,sha256=hashes)
(HERE/'checkpoint.json').write_text(json.dumps(checkpoint,indent=2)+'\n')
print(json.dumps({k:v for k,v in checkpoint.items() if k not in {'sha256','experiments'}},indent=2))
