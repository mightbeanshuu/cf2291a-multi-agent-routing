#!/usr/bin/env python3
# fx.py [-r REPS] [-s "inst ..."] BIN [BIN...] : fixed-width (FBFIX builds) exactness + CPU, bins interleaved per instance.
# FXMED=1 uses the median instead of the min (for runs under a deliberate cache-thrashing neighbour).
# prints per instance checksums (A,B,md5 of output) per bin, min-of-REPS beam CPU and phase CPU; totals + ratio vs first bin.
import subprocess,sys,os,hashlib,re
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
a=sys.argv[1:];R=3;SET='lp16/t01a lp16/t14a lp16/t17a lp16/s10a lp16/s23a lp16/c06a lps12/s30c lps12/s41c'
while a and a[0].startswith('-'):
    if a[0]=='-r':R=int(a[1]);a=a[2:]
    elif a[0]=='-s':SET=a[1];a=a[2:]
bins=a;PH=['auc','full','gen','sel','dedup','nth','expand']
bins=list(dict.fromkeys(bins));tot={b:0.0 for b in bins};tin={b:0.0 for b in bins};tph={b:{p:0.0 for p in PH} for b in bins};usr={b:0.0 for b in bins};same=True
for t in SET.split():
    res={b:[] for b in bins}
    for r in range(R):
        for b in bins:
            p=subprocess.run(['/usr/bin/time','-p',ROOT+'/claude-v8/fast/bin/'+b],stdin=open(ROOT+'/benchmarks/'+t+'.in'),capture_output=True,env=dict(os.environ,ROUTE_SEED='1',ROUTE_CLOCK='2.55'))
            e=p.stderr.decode();m=re.search(r'chk (\w+) (\w+) beamcpu ([\d.]+) wsum (\d+) score ([\d.]+)',e)
            ph=dict(re.findall(r'(auc|full|gen|sel|dedup|nth|expand) ([\d.]+)',e.split('inst ')[0]));ins=float(re.search(r'beamins ([\d.]+)',e).group(1));u=float(re.search(r'user\s+([\d.]+)',e).group(1))
            res[b].append((m.group(1),m.group(2),hashlib.md5(p.stdout).hexdigest()[:8],float(m.group(3)),{k:float(v) for k,v in ph.items()},m.group(5),u,ins))
    line=t
    for b in bins:
        x=res[b];cpu=(sorted(v[3] for v in x)[len(x)//2] if os.environ.get('FXMED') else min(v[3] for v in x));tot[b]+=cpu;usr[b]+=min(v[6] for v in x);tin[b]+=x[0][7]
        for p in PH:tph[b][p]+=min(v[4][p] for v in x)
        ok=all(v[:3]==res[bins[0]][0][:3] for v in x);same&=ok
        okA=x[0][0]==res[bins[0]][0][0]
        line+=' | %s %s %s %s %s cpu %.3f%s'%(b,x[0][0][:8],x[0][1][:8],x[0][2],x[0][5],cpu,'' if ok else (' DIFF(B/out only)' if okA and x[0][2]==res[bins[0]][0][2] else ' DIFF'))
    print(line,flush=True)
for b in bins:
    print('TOTAL %-10s beamcpu %.3f (x%.3f) Ginstr %.2f (x%.3f) user %.2f | '%(b,tot[b],tot[bins[0]]/tot[b],tin[b],tin[bins[0]]/tin[b],usr[b])+' '.join('%s %.3f'%(p,tph[b][p]) for p in PH))
print('ALL IDENTICAL' if same else 'CHECKSUMS DIFFER')
