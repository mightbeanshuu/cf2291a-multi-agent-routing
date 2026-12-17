import json,os,subprocess,sys,time,argparse
from pathlib import Path
H=Path(__file__).resolve().parent;ROOT=H.parents[1];sys.path.insert(0,str(ROOT))
from official_check import compare
ap=argparse.ArgumentParser();ap.add_argument('--holdout',action='store_true');ap.add_argument('--width',default='3000');a=ap.parse_args()
D=H/('delayed-holdout' if a.holdout else 'delayed-pilot');D.mkdir(exist_ok=True);rows=[]
cases=([f'{f}-{s}' for f in ['f01','f02','f14'] for s in [913101,913102,913103,913104]] if a.holdout else ['f01','f02','f04','f05','f12','f14','f18','f25'])
for ci,case in enumerate(cases):
 inp=H/f'holdout/{case}.in' if a.holdout else ROOT/f'claude-v8/basin/inst/{case}.in'
 ref=H/f'holdout/{case}.out' if a.holdout else ROOT/f'claude-v8/basin/champ/{case}_1.85.out'
 arms=[(1,0),(3,0),(3,1)]
 for ratio,phase in arms if ci%2==0 else arms[::-1]:
  out=D/f'{case}-r{ratio}-p{phase}.out'
  env=dict(os.environ,DELAY_RATIO=str(ratio),DELAY_PHASE=str(phase))
  p=subprocess.run([str(H/'delayed_probe'),str(inp),str(ref),a.width,'0'],capture_output=True,env=env,timeout=60)
  assert p.returncode==0,p.stderr
  out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr)
  row=dict(case=case,ratio=ratio,phase=phase,width=int(a.width),**json.loads(p.stderr),**compare(inp,out));assert row['valid'];rows.append(row)
  (D/'report.json').write_text(json.dumps(rows,indent=2));print(json.dumps(row),flush=True)
