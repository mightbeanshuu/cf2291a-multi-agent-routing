from pathlib import Path
import os,sys,subprocess,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c924-assignment-linear';dest.mkdir(exist_ok=True)
rows=[]
for case in ['sp11/t10','lp16/s10a']:
    inp=ROOT/'benchmarks'/f'{case}.in';order=ROOT/'claude-v8/lsra/ord'/f'{case.replace("/","_")}.ord'
    n=int(inp.read_text().split()[0])
    for name,k in [('dense',24),('linear12',12),('linear24',24),('linear48',48)]:
        binary=ROOT/('claude-v8/why/tailbeam' if name=='dense' else 'experiments/codex-924/linear-assignment')
        p=subprocess.run([str(binary),str(inp),str(order),str(n-150),'200'],env=dict(os.environ,TB_COST='2',TB_CW='.5',TB_LAM='.9',TB_K=str(k)),capture_output=True,timeout=60)
        out=dest/f'{case.replace("/","-")}-{name}.out';out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr)
        assert p.returncode==0,(case,name,p.stderr)
        row=dict(case=case,name=name,**compare(inp,out),meta=p.stderr.decode().strip());assert row['valid'],row
        rows.append(row);(dest/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
