from pathlib import Path
import json
H=Path(__file__).resolve().parent;D=H.parents[1]/'results/c925-completions'
reports=json.loads((D/'fit.json').read_text());r=next(x for x in reports if x['family']=='all' and x['band']=='all' and len(x['features'])==5)
assert r['metrics']['train']['groups']==32,r
# Frozen all-instance model, trained only on the eight designated training inputs.
(D/'frozen-model.json').write_text(json.dumps(r,indent=2))
s=(H/'build_rank.py').read_text();s=s.replace("D=H.parents[1]/'results/c925-cheap'", "D=H.parents[1]/'results/c925-completions'")
s=s.replace("r=json.loads((D/'fit.json').read_text())[1]", "r=json.loads((D/'frozen-model.json').read_text())")
s=s.replace("H/'rank.cpp'", "H/'rank-complete.cpp'")
exec(compile(s,str(H/'build_rank.py'),'exec'),{'__file__':str(H/'build_rank.py')})
s=(H/'pilot.py').read_text().replace("H/'rank'", "H/'rank-complete'").replace("default='rank-pilot'", "default='rank-complete-pilot'");(H/'pilot_complete.py').write_text(s)
