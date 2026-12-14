import json,os,subprocess
from benchmark import ROOT
from official_check import compare
folder=ROOT/'results/special';folder.mkdir(exist_ok=True);rows=[]
for path in sorted((ROOT/'benchmarks/special').glob('*.in')):
 for name,exe in [('v3','bin/solver-v3'),('window-dp','bin/solver-lns'),('assignment','bin/solver-assignment')]:
  label=path.stem+'-'+name;out=folder/(label+'.out')
  proc=subprocess.run([str(ROOT/exe)],input=path.read_text(),text=True,capture_output=True,env=dict(os.environ,ROUTE_SECONDS='1.5',ROUTE_SEED='976'),timeout=5)
  out.write_text(proc.stdout);out.with_suffix('.stderr').write_text(proc.stderr);assert proc.returncode==0,proc.stderr
  row=dict(case=path.stem,config=name);row.update(json.loads(proc.stderr));row.update(compare(path,out));rows.append(row);(folder/'report.json').write_text(json.dumps(rows,indent=2));print(label,row['official_score'],row.get('assignment_score'),flush=True)
