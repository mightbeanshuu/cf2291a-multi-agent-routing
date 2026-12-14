from pathlib import Path
import os,sys,json,subprocess
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
folder=ROOT/'results/c918-fixed';folder.mkdir(exist_ok=True);rows=[]
for case in ['c918-holdout/t01','c918-holdout/t03','c918-holdout/t04','c918-holdout/t05','c918-holdout/t15','c918-holdout/t17','c918-holdout/t18','c918-holdout/t22','c918-holdout/t10','c918-holdout/t23']:
 path=ROOT/'benchmarks'/f'{case}.in';tag=case.replace('/','-')
 for name in ['current-baseline-fixed','smooth-full-fixed']:
  out=folder/f'{tag}-{name}.out';proc=subprocess.run([str(ROOT/'experiments/codex-918'/name)],input=path.read_bytes(),capture_output=True,env=dict(os.environ,DB_WIDTH='5000'),timeout=90)
  out.write_bytes(proc.stdout);out.with_suffix('.stderr').write_bytes(proc.stderr);assert proc.returncode==0,proc.stderr
  row=dict(case=case,name=name,**compare(path,out),meta=json.loads(proc.stderr));assert row['valid'];rows.append(row)
  (folder/'report.json').write_text(json.dumps(rows,indent=2));print(case,name,round(row['official_score'],6),row['meta'],flush=True)
d=[]
for c in {r['case'] for r in rows}:
 p={r['name']:r['official_score'] for r in rows if r['case']==c};d.append(p['smooth-full-fixed']-p['current-baseline-fixed'])
summary=dict(gain=sum(d),wins=sum(x>1e-8 for x in d),ties=sum(abs(x)<=1e-8 for x in d),losses=sum(x< -1e-8 for x in d),runs=len(rows));(folder/'summary.json').write_text(json.dumps(summary,indent=2));print(summary)
