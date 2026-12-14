from pathlib import Path
import os,subprocess,sys,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
from local_judge import read_instance,judge
dest=ROOT/'results/c924-repair';dest.mkdir(exist_ok=True);rows=[]
for case,ref in [('nw9/d01','d01_best_49.2545.ord'),('nw9/s10','s10_best_37.922.ord')]:
    path=ROOT/'benchmarks'/f'{case}.in';tag=case.replace('/','-');reference=ROOT/'claude-v8/why'/ref;baseline=judge(read_instance(path),reference.read_text());assert baseline['valid']
    for cut,temp in [('.1','0'),('.25','0'),('.5','0'),('.25','.05'),('.5','.05')]:
        out=dest/f'{tag}-{cut}-{temp}.out'
        p=subprocess.run([str(ROOT/'experiments/codex-924/agglomerate')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,AC_REF=str(reference),AC_CUT=cut,AC_TEMP=temp,AC_PASSES='100000',AC_SECONDS='5',AC_ETA='0'),timeout=90)
        out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr);assert p.returncode==0,p.stderr
        row=dict(case=case,cut=cut,temp=temp,**compare(path,out),meta=json.loads(p.stderr));assert row['valid'],row;row['gain']=row['official_score']-baseline['score'];rows.append(row)
        (dest/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
(dest/'summary.json').write_text(json.dumps(dict(valid=len(rows),best_gain=max(r['gain'] for r in rows)),indent=2))
