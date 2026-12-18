#!/usr/bin/env python3
# ins.py BIN... : one FIXW-6000 run per binary per copy (3 jobs): beam hashes must equal the first binary's; prints beam instructions (G) and ratio
import subprocess,os,sys,concurrent.futures as cf,math
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
ins='mirror9/t01 mirror9/t03 mirror9/t11 mirror9/t15 mirror9/t17 mirror9/t21 lp16/s10a ms7e/t10_e1'.split()
bins=sys.argv[1:]
def run(b,f):
    env=dict(os.environ);env['ROUTE_SECONDS']='1.85'
    p=subprocess.run([b],stdin=open(R+'/benchmarks/'+f+'.in'),capture_output=True,text=True,env=env)
    h=[l.split()[1:3] for l in p.stderr.split('\n') if l.startswith('FB ')]
    c=[l for l in p.stderr.split('\n') if l.startswith('FBC')][0].split()
    return h,int(c[2])/1e9
with cf.ThreadPoolExecutor(3) as ex:
    fu={(b,f):ex.submit(run,b,f) for f in ins for b in bins}
lg={b:[] for b in bins};ok=True
for f in ins:
    r0=fu[(bins[0],f)].result();line=f.split('/')[-1].ljust(7)
    for b in bins:
        r=fu[(b,f)].result();same=r[0]==r0[0];ok&=same
        line+=' %s %.2fG x%.3f%s'%(os.path.basename(b)[:6],r[1],r0[1]/r[1],'' if same else ' HASHDIFF');lg[b].append(math.log(r0[1]/r[1]))
    print(line)
print('all hashes identical:',ok,' beams per copy:',len(fu[(bins[0],ins[0])].result()[0]))
for b in bins: print('%-10s instr geo x%.3f'%(os.path.basename(b),math.exp(sum(lg[b])/len(lg[b]))))
