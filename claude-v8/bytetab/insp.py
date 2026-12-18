#!/usr/bin/env python3
# insp.py BIN_in... : per-phase instruction counts (FIXW 6000 _in builds; PROF fields = G instr full gen sel child), beam hashes must match the first
import subprocess,os,sys,concurrent.futures as cf,math
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
ins=os.environ.get('INS','claude-v8/allf/f18 claude-v8/allf/f12 claude-v8/allf/f05 claude-v8/allf/f25 benchmarks/mirror9/t03 benchmarks/mirror9/t21 benchmarks/mirror9/t15 benchmarks/lp16/s10a').split()
bins=sys.argv[1:]
def run(b,f):
    env=dict(os.environ);env['ROUTE_SECONDS']='1.85'
    p=subprocess.run([b],stdin=open(R+'/'+f+'.in'),capture_output=True,text=True,env=env)
    h=[l.split()[1:3] for l in p.stderr.split('\n') if l.startswith('FB ')]
    c=[l for l in p.stderr.split('\n') if l.startswith('FBC')][0].split()
    pr=[float(x) for x in [l for l in p.stderr.split('\n') if l.startswith('PROF')][0].split()[1:5]]
    return h,int(c[2])/1e9,pr
with cf.ThreadPoolExecutor(int(os.environ.get('NJ','3'))) as ex:
    fu={(b,f):ex.submit(run,b,f) for f in ins for b in bins}
lg={b:[[],[]] for b in bins};ok=True
for f in ins:
    r0=fu[(bins[0],f)].result();line=f.split('/')[-1].ljust(5)
    for b in bins:
        r=fu[(b,f)].result();same=r[0]==r0[0];ok&=same
        line+=' | %s tot %.2fG x%.3f gen %.2fG x%.3f'%(os.path.basename(b)[:5],r[1],r0[1]/r[1],r[2][1],r0[2][1]/r[2][1])+('' if same else ' HASHDIFF')
        lg[b][0].append(math.log(r0[1]/r[1]));lg[b][1].append(math.log(r0[2][1]/r[2][1]))
    print(line,flush=True)
print('all hashes identical:',ok)
for b in bins: print('%-8s total instr geo x%.3f  gen instr geo x%.3f'%(os.path.basename(b),math.exp(sum(lg[b][0])/len(lg[b][0])),math.exp(sum(lg[b][1])/len(lg[b][1]))))
