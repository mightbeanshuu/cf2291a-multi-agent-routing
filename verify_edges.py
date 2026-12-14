import json,os,subprocess,math
from benchmark import ROOT,generate,write,cost
from official_check import compare
folder=ROOT/'benchmarks/edges';folder.mkdir(exist_ok=True);dest=ROOT/'results'/os.environ.get('VERIFY_TAG','edges');dest.mkdir(exist_ok=True);rows=[]
cases=[]
d=dict(n=1,L=200000,B=2500000000,agents=[(0,50000,10000,10000)],S=[[0]],R=[[0]],edges=[],windows=[(0,0)])
cases.append(('one-zero-quality',d,2500000000))
d,_=generate(22,'random',21099);d['agents']=[(q,0,1,1) for q,o,pi,po in d['agents']];d['L']=1;d['B']=22;cases.append(('subset-22',d,22))
n=500;maximum=dict(n=n,L=200000,agents=[(100,50000,10000,10000)]*n,S=[[0 if i==j else 100 for j in range(n)] for i in range(n)],R=[[0 if i==j else 1 for j in range(n)] for i in range(n)],edges=[],windows=[(0,n-1)]*n)
maximum['B']=cost(maximum,list(range(n)));cases.append(('maximum-integers',maximum,maximum['B']))
for name,d,expected_cost in cases:
 path=folder/(name+'.in');write(d,path);out=dest/(name+'.out');p=subprocess.run([str(ROOT/os.environ.get('VERIFY_EXE','bin/solver'))],input=path.read_text(),text=True,capture_output=True,env=dict(os.environ,ROUTE_SECONDS='4.45'),timeout=6)
 assert p.returncode==0,p.stderr
 out.write_text(p.stdout);meta=json.loads(p.stderr);checked=compare(path,out)
 assert checked['valid'] and meta['cost']==expected_cost,(meta,checked)
 if name=='one-zero-quality':assert abs(checked['official_score']-100/math.e)<1e-8
 if name=='maximum-integers':assert abs(checked['official_score']-100*math.exp(-1-.002*499))<1e-8
 rows.append(dict(case=name,**meta));print(name,checked['official_score'],meta.get('cost_optimal_start'),flush=True)
(dest/'report.json').write_text(json.dumps(rows,indent=2))
