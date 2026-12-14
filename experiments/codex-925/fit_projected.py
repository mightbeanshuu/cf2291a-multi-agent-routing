from pathlib import Path
import json
H=Path(__file__).resolve().parent;R=H.parents[1];D=R/'results/c925-projected';rr=json.loads((R/'results/c925-completions/report.json').read_text());changed=[]
for row in rr:
 stem=row['split']+'-'+row['case'].replace('/','-');p=D/(stem+'.jsonl')
 if not p.exists():continue
 new=[json.loads(s) for s in p.read_text().splitlines()];old=[json.loads(s) for s in (R/'results/c925-cost2'/(stem+'.jsonl')).read_text().splitlines()]
 new=[s for s in new if s['depth']==row['depth']];old=[s for s in old if s['depth']==row['depth']]
 if len(new)!=16:continue
 a,b=new[row['idx']],old[row['idx']];assert a['prefix']==b['prefix'],stem
 changed.append(dict(row,features=a['features']))
(D/'report.json').write_text(json.dumps(changed,indent=2))
s=(H/'fit_complete.py').read_text().replace('c925-completions','c925-projected')
s=s.replace("[[0,1,2,3,4],[0,1,2,3,4,5,6,7,10],[0,2]]","[[0,1,2,3,4,5,6,7],[0,1,2,3,4,5,6,7,10],[0,1,2,3,4]]")
s=s.replace("if len(x['features'])==5", "if len(x['features'])==8")
exec(compile(s,str(H/'fit_complete.py'),'exec'),{'__file__':str(H/'fit_complete.py')})
reports=json.loads((D/'fit.json').read_text());r=next(x for x in reports if x['family']=='all' and x['band']=='all' and len(x['features'])==8)
assert r['metrics']['train']['groups']==32,r
# Do not overwrite the frozen coefficients after inspecting holdout results.
p=D/'frozen-model.json'
if not p.exists():p.write_text(json.dumps(r,indent=2))
