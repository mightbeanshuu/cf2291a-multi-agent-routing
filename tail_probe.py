"""Compare finishers from identical saved routes; source rewriting is test-only."""
import hashlib,json,os,subprocess,time
from benchmark import ROOT
from official_check import compare
dest=ROOT/'results/tail-probe';dest.mkdir(exist_ok=True)
configs=['solver-v4','solver-beam','solver-beamwide','solver-slotassign']
inject=r'''
  if(const char* path=getenv("TAIL_START")){
   ifstream input(path);vector<int> warm(n),pos(n),seen(n);bool ok=true;
   for(int k=0;k<n;k++){if(!(input>>warm[k])||warm[k]<1||warm[k]>n){ok=false;break;}--warm[k];if(seen[warm[k]]++)ok=false;pos[warm[k]]=k;}
   if(!ok)return 7;
   for(int u=0;u<n;u++){if(pos[u]<l[u]||pos[u]>r[u])ok=false;for(int v:out[u])if(pos[u]>=pos[v])ok=false;}
   Eval z=eval(warm);if(!ok||z.c>B)return 7;
   p=best=minP=warm;cur=bestE=minE=z;found=true;start=Clock::now();
  }
'''
manifest={}
for name in configs:
    raw=(ROOT/(name+'.cpp')).read_text()
    source=raw.replace('#include <random>','#include <random>\n#include <fstream>')
    marker=' if(!exact&&n>1){';assert source.count(marker)==1
    source=source.replace(marker,marker+inject)
    marker='\n  while(true){\n   if((trials++&511)';assert source.count(marker)==1
    source=source.replace(marker,'\n  while(true){\n   if(getenv("TAIL_START"))break;\n   if((trials++&511)')
    path=dest/(name+'.cpp');path.write_text(source)
    subprocess.run(['c++','-O2','-std=c++17',str(path),'-o',str(dest/name)],check=True)
    manifest[name]=dict(original_sha256=hashlib.sha256(raw.encode()).hexdigest(),instrumented_sha256=hashlib.sha256(source.encode()).hexdigest())
(dest/'manifest.json').write_text(json.dumps(manifest,indent=2))
rows=[]
cases=[]
for path in sorted((ROOT/'benchmarks/diverse').glob('*.in')):cases.append((path,ROOT/'results/diverse-full'/f'{path.stem}-v4.out'))
for path in sorted((ROOT/'benchmarks/scattered').glob('*.in')):cases.append((path,ROOT/'results/blocks-full'/f'{path.stem}-619-v4.out'))
for idx,(path,warm) in enumerate(cases):
    initial=compare(path,warm)['official_score']
    for name in configs if idx%2 else list(reversed(configs)):
        out=dest/f'{path.parent.name}-{path.stem}-{name}.out'
        env=dict(os.environ,ROUTE_SECONDS='.6',ROUTE_SEED='789',TAIL_START=str(warm))
        t=time.perf_counter();run=subprocess.run([str(dest/name)],input=path.read_text(),text=True,capture_output=True,env=env,timeout=6);wall=time.perf_counter()-t
        out.write_text(run.stdout);out.with_suffix('.stderr').write_text(run.stderr);assert run.returncode==0,run.stderr
        row=dict(case=str(path.relative_to(ROOT)),config=name,initial=initial,wall=wall,**compare(path,out))
        row['gain']=row['official_score']-initial;assert row['gain']>=-1e-8,row
        rows.append(row);(dest/'report.json').write_text(json.dumps(rows,indent=2));print(path.stem,name,round(row['gain'],6),flush=True)
summary={name:sum(r['gain'] for r in rows if r['config']==name) for name in configs}
(dest/'summary.json').write_text(json.dumps(summary,indent=2));print(summary,flush=True)
