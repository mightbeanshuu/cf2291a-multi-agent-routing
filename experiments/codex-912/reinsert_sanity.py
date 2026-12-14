import sys,json,subprocess,os,itertools,random,tempfile
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from benchmark import generate,write
from local_judge import judge
rows=[]
with tempfile.TemporaryDirectory(dir=ROOT/'results') as tmp:
 tmp=Path(tmp)
 for trial in range(8):
  d,w=generate(7,['random','windows','dense','tight'][trial%4],19812+trial)
  d['agents']=[(a[0],0,1,1) for a in d['agents']];d['B']=10**12;d['R']=[[0]*7 for _ in range(7)]
  path=tmp/'case.in';write(d,path);ref=tmp/'ref.out';ref.write_text(' '.join(str(x+1) for x in w))
  run=subprocess.run([str(ROOT/'experiments/codex-912/reinsert')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,REF_ORDER=str(ref),RI_K='7',RI_SECONDS='.02'))
  assert run.returncode==0,run.stderr
  got=judge(d,run.stdout.decode());assert got['valid'];best=max(judge(d,' '.join(str(x+1) for x in p))['score'] for p in itertools.permutations(range(7)))
  assert abs(got['score']-best)<1e-8,(trial,got,best)
  rows.append(dict(trial=trial,score=got['score'],optimal=best))
(ROOT/'results/c912-reinsert-sanity.json').write_text(json.dumps(rows,indent=2));print('8 all-agent reinsertion cases match exhaustive optimum')
