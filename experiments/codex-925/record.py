from pathlib import Path
import json,hashlib
H=Path(__file__).resolve().parent;R=H.parents[1]
manifest={'baseline':'releases/T16/submission.cpp','official_baseline_score':910.890,'target':912,'target_verified':False,'method':'Learned cutoff correction trained on residual assignment labels, with and without a residual ordering-cost surrogate. Current experiment: entropic backup-link evaluator.','data':{},'experiments':{},'files':{}}
for tag in ['distill','cheap','cost','cost2']:
 p=R/f'results/c925-{tag}/collect.json'
 if p.exists():
  rows=json.loads(p.read_text());manifest['data'][tag]={'instances':len(rows),'samples':sum(r['samples'] for r in rows),'all_final_outputs_valid':all(r['valid'] for r in rows),'note':'All groups reuse the same 16 instances; counts across datasets are not independent samples.'}
for tag in ['rank-pilot','rank-cost-pilot','rank-cost-hold','soft10','soft10-hold','soft20','soft5']:
 p=R/f'results/c925-{tag}/summary.json'
 if p.exists():manifest['experiments'][tag]=json.loads(p.read_text())
for p in H.iterdir():
 if p.suffix in ['.py','.cpp','.md']:manifest['files'][p.name]=hashlib.sha256(p.read_bytes()).hexdigest()
(H/'checkpoint.json').write_text(json.dumps(manifest,indent=2));print('saved',len(manifest['experiments']),'experiments')
