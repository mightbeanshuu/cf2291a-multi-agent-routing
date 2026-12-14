from pathlib import Path
import sys,subprocess,os,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from benchmark import generate,write
from official_check import compare
folder=ROOT/'results/c915-matching-check';folder.mkdir(exist_ok=True);rows=[]
for seed in range(18):
 d,w=generate(12+seed%4,['random','windows','dense','planted','risk','chain'][seed%6],53100+seed);path=folder/f'{seed}.in';write(d,path)
 run=subprocess.run([str(ROOT/'experiments/codex-915/matching-check2')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,MB_WIDTH='8',MB_K='16',MB_HG='0.3'),timeout=20)
 out=path.with_suffix('.out');out.write_bytes(run.stdout);out.with_suffix('.stderr').write_bytes(run.stderr)
 row=dict(seed=seed,code=run.returncode)
 if run.returncode==0:row.update(compare(path,out))
 else:row['error']=run.stderr.decode()
 rows.append(row);print(row,flush=True)
(folder/'report.json').write_text(json.dumps(rows,indent=2))
