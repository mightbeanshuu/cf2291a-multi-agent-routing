from pathlib import Path
import sys,subprocess,os,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
folder=ROOT/'results/c915-fragment';folder.mkdir(exist_ok=True);rows=[]
for case in ['t01','t03','t06','t10','t15','t19','t23','t05']:
 path=ROOT/'benchmarks/mirror7'/f'{case}.in';ref=ROOT/'results/c915-marginal'/f'{case}-0.out';base=compare(path,ref)['official_score']
 for cut in ['0.15','0.3','0.5']:
  run=subprocess.run([str(ROOT/'experiments/codex-915/fragment')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,REF_ORDER=str(ref),FR_CUT=cut,FR_WIDTH='1000',FR_SECONDS='3',FR_PASSES='100'),timeout=15)
  out=folder/f'{case}-{cut}.out';out.write_bytes(run.stdout);out.with_suffix('.stderr').write_bytes(run.stderr);assert run.returncode==0,run.stderr
  row=dict(case=case,cut=cut,baseline=base,**compare(path,out),meta=json.loads(run.stderr));rows.append(row)
  (folder/'report.json').write_text(json.dumps(rows,indent=2));print(case,cut,round(row['official_score']-base,6),row['meta'],flush=True)
