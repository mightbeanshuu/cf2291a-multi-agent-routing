from pathlib import Path
import sys,json,random,hashlib
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from local_judge import read_instance
from benchmark import write
dest=ROOT/'benchmarks/c924-sparse-edges';dest.mkdir(exist_ok=True);rows=[]
for tag,parent in [('s10a','t10'),('s10b','t10'),('s23a','t23'),('s23b','t23')]:
 d=read_instance(ROOT/'benchmarks/lp16'/f'{tag}.in');m=read_instance(ROOT/'benchmarks/mirror7'/f'{parent}.in')
 assert d['agents']==m['agents'] and d['windows']==m['windows'] and d['R']==m['R']
 d['S']=m['S'];path=dest/f'{tag}.in';write(d,path)
 rows.append(dict(case=tag,links_from=f'mirror7/{parent}',constraints_from=f'lp16/{tag}',n=d['n'],edges=len(d['edges']),sha256=hashlib.sha256(path.read_bytes()).hexdigest()))
(dest/'manifest.json').write_text(json.dumps(dict(purpose='Combine the original sparse link distribution (closer to latest official assignment probe) with measured local precedence structure. Synthetic diagnostic instances, not exact copies of official tests.',cases=rows),indent=2))
print('Wrote four sparse inputs with original links and local precedence edges.')
