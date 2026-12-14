#!/usr/bin/env python3
# run.py TAG BIN ENV(k=v,k=v|-) SEEDS(1,2) TESTS... : paired runs BIN+ENV vs frag/bin/k1clk, same seed, 2 procs at once, ROUTE_CLOCK 2.55
# tests: tNN -> benchmarks/mirror7/tNN.in ; sNN_k -> fam/inst/sNN_k.in . Appends to res.txt; deletes outputs.
import sys, os, subprocess, concurrent.futures as cf
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'; D=R+'/claude-v8/qroute'
tag,binp,envs,seeds,tests=sys.argv[1],sys.argv[2],sys.argv[3],sys.argv[4].split(','),sys.argv[5:]
extra={} if envs=='-' else dict(kv.split('=') for kv in envs.split(','))
def path(t): return R+'/benchmarks/mirror7/%s.in'%t if t.startswith('t') else R+'/claude-v8/fam/inst/%s.in'%t
def one(cmd,t,s,o,ex):
    env=dict(os.environ);env['ROUTE_CLOCK']=os.environ.get('CLK','2.55');env['ROUTE_SEED']=s;env.update(ex)
    subprocess.run(cmd+' < %s > %s 2>/dev/null'%(path(t),o),shell=True,env=env)
    sc=subprocess.run([R+'/bin/local_scorer',path(t),o],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    os.remove(o);return float(sc.split()[-1]) if 'points' in sc else 0.0
for t in tests:
    for s in seeds:
        with cf.ThreadPoolExecutor(2) as ex:
            a=ex.submit(one,D+'/'+binp,t,s,'%s/out_%s_%s_%s_a.out'%(D,tag,t,s),extra)
            b=ex.submit(one,R+'/claude-v8/frag/bin/k1clk',t,s,'%s/out_%s_%s_%s_b.out'%(D,tag,t,s),{})
            ra,rb=a.result(),b.result()
        d=100*(ra-rb)/rb if rb>0 else 0
        line='%s %s %s %.4f %.4f %+.3f'%(tag,t,s,ra,rb,d)
        open(D+'/res.txt','a').write(line+'\n');print(line,flush=True)
