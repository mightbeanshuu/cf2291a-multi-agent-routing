from pathlib import Path
import json,hashlib
root=Path(__file__).resolve().parents[2];rows=[]
for name in ['rank','gls','cycle','rank-iterate','window','edge','smooth','balance','reinforce','backbone','curvature','smooth-full','smooth-holdout']:
 p=root/'results'/('c918-'+name)/'report.json'
 if not p.exists():continue
 data=json.loads(p.read_text());entry=dict(method=name,runs=len(data),valid=sum(r.get('valid',False) for r in data),report=str(p.relative_to(root)))
 if name in ['rank','cycle','smooth','balance']:
  key='mix' if name=='rank' else 'weight';entry['totals']={str(k):sum(r['official_score'] for r in data if r[key]==k) for k in sorted({r[key] for r in data})}
 rows.append(entry)
manifest=dict(target=910,achieved=False,scope='Synthetic local instances only; no new official submission.',experiments=rows,total_runs=sum(r['runs'] for r in rows),valid=sum(r['valid'] for r in rows),sources={p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in (root/'experiments/codex-918').glob('*') if p.suffix in ['.cpp','.h','.py']})
(root/'experiments/codex-918/manifest.json').write_text(json.dumps(manifest,indent=2));print(json.dumps(rows,indent=2))
