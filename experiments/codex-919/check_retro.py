from pathlib import Path
import json,os,subprocess,sys
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT))
from benchmark import generate,write
from official_check import compare
folder=ROOT/'results/c919-retro-check'
folder.mkdir(exist_ok=True)
rows=[]
for k in range(24):
    n=[6,12,35,70][k//6]
    family=['random','windows','dense','tight','risk','chain'][k%6]
    data,_=generate(n,family,91900+k)
    path=folder/f'{n}-{family}.in'
    write(data,path)
    out=path.with_suffix('.out')
    for mode in ['8','-8']:
        out=folder/f'{n}-{family}-{mode}.out'
        proc=subprocess.run([str(ROOT/'experiments/codex-919/retro-check')],input=path.read_bytes(),capture_output=True,
            env=dict(os.environ,DB_WIDTH='100',DB_WEIGHT=mode),timeout=30)
        out.write_bytes(proc.stdout);out.with_suffix('.stderr').write_bytes(proc.stderr)
        assert proc.returncode==0,(k,mode,proc.stderr)
        row=dict(n=n,family=family,mode=mode,**compare(path,out))
        assert row['valid'],row
        rows.append(row)
(folder/'report.json').write_text(json.dumps(rows,indent=2))
print('Passed',len(rows),'ASan/UBSan cases, with every final beam state checked for exact cost, edge value, windows and precedence.')
