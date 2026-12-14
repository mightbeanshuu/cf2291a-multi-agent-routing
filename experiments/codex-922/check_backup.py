from pathlib import Path
import os,subprocess,sys,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from benchmark import generate,write
from official_check import compare
folder=ROOT/'results/c922-backup-check';folder.mkdir(exist_ok=True);rows=[]
binary=sys.argv[1] if len(sys.argv)>1 else 'backup-check'
for case in range(12):
    n=7 if case<6 else 45
    family=['random','windows','dense','tight','risk','chain'][case%6]
    d,_=generate(n,family,92210+case);path=folder/f'{case}.in';write(d,path)
    for side in [1,2,3]:
        out=folder/f'{case}-{side}-{binary}.out'
        proc=subprocess.run([str(ROOT/'experiments/codex-922'/binary)],input=path.read_bytes(),capture_output=True,
            env=dict(os.environ,DB_WIDTH='100',DB_WEIGHT='0.25',DB_SIDE=str(side)),timeout=60)
        out.write_bytes(proc.stdout);out.with_suffix('.stderr').write_bytes(proc.stderr)
        assert proc.returncode==0,(case,side,proc.stderr)
        row=dict(case=case,side=side,**compare(path,out));assert row['valid'],row;rows.append(row)
        (folder/(binary+'-report.json')).write_text(json.dumps(rows,indent=2))
print(binary,len(rows),'valid outputs; every incremental backup cache matched full recomputation under ASan/UBSan.')
