from pathlib import Path
import sys,random,json,hashlib
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from local_judge import read_instance
from benchmark import write
folder=ROOT/'benchmarks/c918-holdout';folder.mkdir(exist_ok=True);rows=[]
for case,source in [('t01','mirror7/t01'),('t03','mirror7/t03'),('t04','mirror8/t04'),('t05','mirror7/t05'),('t15','mirror7/t15'),('t17','mirror8/t17'),('t18','mirror7/t18'),('t22','mirror7/t22'),('t10','sparse5/t10'),('t23','sparse5/t23')]:
 path=ROOT/'benchmarks'/f'{source}.in';d=read_instance(path);n=d['n'];seed=91812000+int(case[1:]);rng=random.Random(seed)
 for mat in ['S','R']:
  vals=[d[mat][i][j] for i in range(n) for j in range(n) if i!=j];rng.shuffle(vals);it=iter(vals);d[mat]=[[next(it) if i!=j else 0. for j in range(n)] for i in range(n)]
 out=folder/f'{case}.in';assert not out.exists();write(d,out);rows.append(dict(source=source,output=case,seed=seed,sha256=hashlib.sha256(out.read_bytes()).hexdigest()))
(folder/'manifest.json').write_text(json.dumps(rows,indent=2));print('Generated',len(rows),'held-out instances; costs and constraints retained, off-diagonal gains and risks independently shuffled.')
