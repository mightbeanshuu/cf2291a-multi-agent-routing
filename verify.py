#!/usr/bin/env python3
import hashlib,itertools,json,math,os,subprocess,tempfile
from pathlib import Path
from local_judge import judge,read_instance
from benchmark import generate,write,ROOT
checks=0

def check(condition,why):
    global checks
    assert condition,why
    checks+=1

def solve(path,exe=None,seconds=.4):
    exe=exe or os.environ.get('VERIFY_EXE','bin/solver')
    p=subprocess.run([str(ROOT/exe)],input=path.read_text(),text=True,capture_output=True,env=dict(os.environ,ROUTE_SECONDS=str(seconds)),timeout=5)
    check(p.returncode==0,p.stderr)
    d=read_instance(path);j=judge(d,p.stdout);check(j['valid'],(path,j,p.stderr));return d,j,json.loads(p.stderr)

s1=read_instance(ROOT/'sample-1.in');s2=read_instance(ROOT/'sample-2.in')
check(judge(s1,'2 1 3 4')['cost']==113,'sample1 cost')
check(judge(s2,'2 3 1')['cost']==301,'sample2 cost')
check(not judge(s2,'1 2 3')['valid'],'budget reject')
check(not judge(s1,'2 3 1 4')['valid'],'precedence reject')
for bad in ('2 1 3 3','2 1 3','2 1 3 4 5','+2 1 3 4','2.0 1 3 4','00000000002 1 3 4','2\u00a01 3 4'):
    check(not judge(s1,bad)['valid'],'syntax/permutation '+repr(bad))
check(judge(s1,'0002\t1\r\n3 4')['valid'],'valid lexical alternatives')
z=dict(n=1,L=1,B=2,agents=[(0,0,1,1)],S=[[0]],R=[[0]],edges=[],windows=[(0,0)])
check(abs(judge(z,'1')['score']-100*math.exp(-.5))<1e-12,'U=0 special case')
z['n']=2;z['agents']*=2;z['windows']=[(0,1)]*2;z['S']=z['R']=[[0,0],[0,0]]
check(judge(z,'1 2')['score']==0,'Q+G=0 with U>0')
for path in (ROOT/'benchmarks').glob('*.in'):
    check(judge(read_instance(path),path.with_suffix('.witness').read_text())['valid'],'generator witness '+str(path))
with tempfile.TemporaryDirectory(dir=ROOT/'results') as td:
    path=Path(td)/'case.in'
    for seed in range(24):
        d,w=generate(7,['random','windows','dense','tight','risk','chain'][seed%6],8100+seed);write(d,path)
        d,actual,meta=solve(path)
        optimum=0
        for a in itertools.permutations(range(7)):
            pos=[0]*7
            for k,u in enumerate(a):pos[u]=k
            if any(not l<=pos[u]<=r for u,(l,r) in enumerate(d['windows'])) or any(pos[u]>=pos[v] for u,v in d['edges']):continue
            result=judge(d,' '.join(str(u+1) for u in a));optimum=max(optimum,result['score'])
        check(meta['exact'],'tiny enumeration completed')
        check(abs(actual['score']-optimum)<1e-8,(seed,actual,optimum))
    for family in ('random','windows','dense','tight','planted','risk','chain'):
        d,_=generate(50,family,777);write(d,path);solve(path,os.environ.get('VERIFY_CHECK_EXE','bin/solver-check'),.25)
    for family in ('random','windows','dense'):
        d,_=generate(500,family,889);write(d,path);solve(path,os.environ.get('VERIFY_CHECK_EXE','bin/solver-check'),.3)
report=dict(passed=checks,oracle_instances=24,oracle_n=7,sanitizer_cases=10,
            binaries={key:dict(path=os.environ.get(key,default),sha256=hashlib.sha256((ROOT/os.environ.get(key,default)).read_bytes()).hexdigest())
                      for key,default in [('VERIFY_EXE','bin/solver'),('VERIFY_CHECK_EXE','bin/solver-check')]})
report_path=ROOT/'results'/os.environ.get('VERIFY_REPORT','verification.json')
report_path.parent.mkdir(parents=True,exist_ok=True)
report_path.write_text(json.dumps(report,indent=2));print(json.dumps(report))
