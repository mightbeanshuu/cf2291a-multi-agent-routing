#!/usr/bin/env python3
# idcheck.py BIN_A BIN_B : run both FIXW binaries on every local copy (3 jobs), compare every beam hash line (stderr "FB ...")
import sys,subprocess,glob,concurrent.futures as cf,os
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
ins=sorted(glob.glob(R+'/benchmarks/mirror9/*.in')+glob.glob(R+'/benchmarks/ms7e/*.in')+glob.glob(R+'/benchmarks/lp16/*.in')+glob.glob(R+'/claude-v8/faith/copies/*.in')+glob.glob(R+'/claude-v8/sp2/*.in'))
def run(b,f):
    env=dict(os.environ);env['ROUTE_SECONDS']='1.85'
    p=subprocess.run([b],stdin=open(f),capture_output=True,text=True,env=env)
    fb=[l.split()[1:3] for l in p.stderr.split('\n') if l.startswith('FB ')]
    t=[l.split()[1] for l in p.stderr.split('\n') if l.startswith('FBT')]
    return fb,(float(t[0]) if t else float('nan')),p.stdout
with cf.ThreadPoolExecutor(3) as ex:
    fa={f:ex.submit(run,sys.argv[1],f) for f in ins}; fb={f:ex.submit(run,sys.argv[2],f) for f in ins}
same=0;nb=0;ta=tb=0
for f in ins:
    a,b=fa[f].result(),fb[f].result(); ok=a[0]==b[0]
    same+=ok; nb+=len(a[0])
    if a[1]==a[1]: ta+=a[1];tb+=b[1]
    if not ok or not a[0]: print('DIFF' if not ok else 'NOBEAM',f.replace(R+'/',''),a[0],b[0])
print('instances %d identical %d beams compared %d  beam time A %.2f B %.2f (parallel runs, indicative only)'%(len(ins),same,nb,ta,tb))
