"""Fresh sparse-family cases for the later v12b release audit, no tuning."""
import json, subprocess
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
dest=ROOT/'benchmarks/v12b-audit';dest.mkdir(exist_ok=True)
configs=[
 ('path-decoys-a','gen_sparse.py',[450,2026121101,.10,1.6,.5,1.,0,.02,50,.92]),
 ('path-decoys-b','gen_sparse.py',[430,2026121102,.15,1.55,.5,1.,0,.015,50,.92]),
 ('path-decoys-c','gen_sparse.py',[350,2026121103,.08,1.5,.5,1.,0,.03,50,.92]),
 ('path-decoys-d','gen_sparse.py',[475,2026121104,.12,1.65,.5,1.,0,.01,50,.92]),
 ('sparse-random','gen_sparse_b.py',[440,2026121105,.02,1.6,.10,0]),
 ('clean-path','gen_sparse.py',[400,2026121106,.10,1.6,.5,1.,0,0.,50,.92]),
]
commands=[]
for name,script,args in configs:
 path=dest/(name+'.in');assert not path.exists()
 cmd=['/opt/homebrew/bin/python3',str(ROOT/'claude-v8'/script),str(path),*map(str,args)]
 subprocess.run(cmd,check=True);commands.append(cmd)
(dest/'generation.json').write_text(json.dumps(commands,indent=2)+'\n')
